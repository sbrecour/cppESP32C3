# CLAUDE.md – Sturzerkennung (C++-Projekt, SemCon WS 2026/27)

Kontext für Claude Code. Gilt für alle im Team (Cedric unter Linux, Svea unter Windows).

## Wichtigste Regel: keinen Projektcode schreiben

Laut Vorgabe der Lehrveranstaltung ist KI **nur zur Recherche** erlaubt. Der Einsatz wird in der Doku offengelegt, die Prompts kommen in den Anhang.

- **Keinen Code für dieses Projekt schreiben oder vervollständigen**, weder Firmware noch PC-Programm noch Tests. Auch keine „Beispiel-Implementierung“ unserer Klassen.
- Erlaubt: Konzepte erklären, Fehlermeldungen erklären, auf Doku und Beispiele verweisen, Konfiguration (`platformio.ini`, `CMakeLists.txt`-Aufbau) erklären, Notizen und Pläne pflegen.
- Bei Fehlersuche: sagen, **wo** und **warum** der Fehler liegt, nicht den korrigierten Code liefern.
- **Ausnahme (Entscheidung Cedric, 02.12.2026):** In der Anleitung (geteiltes Dokument, Tab „Lösungen“) dürfen Lösungen mit Code stehen, nach dem Muster Aufgabe → Denkfragen → Lösung. Dort steht ein KI-Hinweis. Code wird **nie direkt in Projektdateien** (`firmware/src/`, `src/`, `app/`, `tests/`) geschrieben, das machen wir selbst.

## Wo was liegt

- **Schritt-für-Schritt-Anleitung bis zum Steckbrett-Test** (geteiltes Dokument, wird live abgehakt): https://claude.ai/artifact/VF2CSYPnMURGRm9Kiv6B5n
  Das ist ein Claude-Docs-Dokument. Lesen und bearbeiten nur über den Claude-Docs-Connector (nicht per Web-Fetch). Zugriff nur, wenn Cedric es geteilt hat.
- **Verdrahtungsplan:** `docs/verdrahtung.drawio.svg` (SVG-Bild mit eingebettetem draw.io-Modell im Attribut `content`; wird in VS Code mit der Erweiterung „Draw.io Integration“ bearbeitet). Beim Ändern Bild und Modell konsistent halten.
- Ausführliche Projektnotizen liegen in Cedrics Obsidian-Vault (nicht im Repo). Das Wichtigste daraus steht hier.

## Projekt in Kürze

Hausnotruf-Demonstrator: Ein Beschleunigungssensor in einer Puppe erkennt Stürze. Der PC zeigt einen Countdown mit Ansage. Zweimal aufs Gerät tippen = „Mir geht's gut“ (Abbruch), sonst „Notruf ausgelöst“ (simuliert). Am Stand versuchen Besucher, Fehlalarme auszulösen.

- Prüfungsleistung, 40 % der Modulnote. Präsentation: SemCon, **Fr 22.01.2027, 11:00–14:30**, TechCampus Foyer.
- Pflicht im Code: Klassenhierarchie mit Polymorphie, Smart Pointer, STL-Container, Tests (`ctest`), CMake (Bibliothek + App + Tests).
- Umfang bewusst klein halten (wir schreiben alles selbst).

## Hardware

- **ESP32-C3 SuperMini** (USB-C direkt am Chip, kein USB-Seriell-Chip, kein Akku; LED GPIO8, BOOT-Taste GPIO9)
- **ADXL345** (GY-291-Modul), I²C, Messbereich **±16 g** (Standard ±2 g schneidet den Aufprall ab)
- Keine weitere Hardware. Gelötet und gedruckt wird im Maker Space der experimenta.

| ADXL345 | SuperMini |
|---|---|
| VCC, CS | 3V3 |
| GND, SDO | GND (Adresse `0x53`) |
| SDA | GPIO6 |
| SCL | GPIO7 |
| INT1 | GPIO5 (Double-Tap-Interrupt) |
| INT2 | GPIO10 (Reserve, derzeit ungenutzt) |

Nicht GPIO8/9 für I²C. Im Code `Wire.begin(6, 7)`.

PlatformIO: `board = esp32-c3-devkitm-1`, `build_flags = -DARDUINO_USB_MODE=1 -DARDUINO_USB_CDC_ON_BOOT=1` (sonst kommt `Serial` nicht über USB).

## Aufbau

```
ADXL345 ──I²C──► ESP32-C3 ──USB──► PC: Erkennung, Countdown, Anzeige, Ton, Protokoll, Tests
```

- **Firmware (`firmware/`):** nur messen und senden, keine Erkennungslogik.
- **PC-Programm:** das eigentliche C++-Projekt (Standard-C++, CMake).

Zeilenformat (einzige Schnittstelle ESP32 ↔ PC, aufgezeichnete Dateien in `data/` gleich):

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g |
| `T;<millis>` | Doppeltippen erkannt |

Geplante Klassen (nur Skizze): `Messquelle` (`SerialSensor`, `DateiQuelle`), `Erkennungsverfahren` (`AufprallErkennung`, `PhasenErkennung`, später `LageErkennung`), `Benachrichtigung` (`BildschirmMeldung`, `Protokoll`, später `Ansage`). Vorschlag: Zustandsautomat als eigene Klasse `Alarmablauf` in der Bibliothek (testbar), `main` nur Quelle wählen, Objekte erzeugen, Schleife.

**UML (Klassen- und Zustandsdiagramm, Mermaid):** `docs/architektur.md`. Beim Ändern der Klassen dort mitpflegen.

Hauptschleife: Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren. Zustände: Überwachen → (Sturz) Countdown 10 s → (`T` nach Sperrzeit) Abgebrochen bzw. (Zeit um) Notruf → zurück auf Überwachen. Zeitbasis = `millis` aus den Zeilen, nicht die PC-Uhr (Dateien verhalten sich wie live, Tests ohne Warten).

Erkennung: Sturz = Fallen (|a| < ~0,5 g) → Aufprall (> ~2,5 g, innerhalb ~0,5 s) → Liegen (~1 g, Lage gekippt). Nach erkanntem Sturz `T`-Zeilen ca. 2 s ignorieren (Nachfedern sieht wie Doppeltippen aus).

## Ordnerstruktur

| Ordner | Inhalt |
|---|---|
| `include/sturz/`, `src/` | Bibliothek `sturz` (Header bzw. Quellen), eingebunden als `#include "sturz/..."` |
| `app/` | Hauptprogramm |
| `tests/` | Testprogramm (`ctest`) |
| `firmware/` | eigenes PlatformIO-Projekt, **nicht** Teil des CMake-Builds |
| `data/` | aufgezeichnete Szenarien im Zeilenformat (für Tests und App) |
| `hardware/gehaeuse/`, `hardware/platine/` | CAD/.stl fürs Gehäuse, Lochraster-Skizzen |
| `docs/` | Schaltplan, Doku, Poster |

`build/` und `firmware/.pio/` sind in `.gitignore`. `.gitkeep`-Dateien halten leere Ordner im Repo und können weg, sobald etwas drinliegt.

## Bewusste Entscheidungen (nicht neu aufrollen ohne Grund)

- Logik auf dem PC, nicht auf dem Chip (Tests, CMake, Pflichtteile in Standard-C++).
- USB-Kabel statt Funk. Kabellos nur ganz optional am Ende: ESP-NOW zu einem zweiten SuperMini am PC.
- Kein Free-Fall-Interrupt für die Erkennung (die soll im eigenen C++-Code stecken). Interrupt nur fürs Doppeltippen.
- VS Code mit PlatformIO (Firmware) und CMake Tools (PC).

## Offene Punkte

- Ist raylib (Fenster, Grafik, Ton) beim Prof erlaubt?
- Was genau zählt als KI-Nutzung?
- Auf welchem Laptop/Betriebssystem läuft die Demo? (Serielle Schnittstelle in C++ unter Windows anders als unter Linux, Windows braucht eigenen Compiler.)

## Windows (Svea)

- Kein Treiber nötig (SuperMini meldet sich als Standard-USB-Seriell-Gerät). Port heißt `COMx`, siehe Geräte-Manager.
- Keine Umlaute oder Leerzeichen im Projektpfad (PlatformIO).
- Nur ein Programm darf den COM-Port gleichzeitig offen haben.
