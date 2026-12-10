# CLAUDE.md – Sturzerkennung (C++-Projekt, SemCon WS 2026/27)

Kontext für Claude Code. Gilt für alle im Team (Cedric unter Linux, Svea unter Windows).

## Wichtigste Regel: keinen Projektcode schreiben

Laut Vorgabe der Lehrveranstaltung ist KI **nur zur Recherche** erlaubt. Der Einsatz wird in der Doku offengelegt, die Prompts kommen in den Anhang.

- **Keinen Code für dieses Projekt schreiben oder vervollständigen**, weder Firmware noch PC-Programm noch Tests. Auch keine „Beispiel-Implementierung“ unserer Klassen.
- Erlaubt: Konzepte erklären, Fehlermeldungen erklären, auf Doku und Beispiele verweisen, Konfiguration (`platformio.ini`, `CMakeLists.txt`-Aufbau) erklären, Notizen und Pläne pflegen.
- Bei Fehlersuche: sagen, **wo** und **warum** der Fehler liegt, nicht den korrigierten Code liefern.
- **Ausnahme (Entscheidung Cedric, 02.12.2026, erweitert 10.12.2026):** In der Anleitung (geteiltes Dokument) dürfen Lösungen mit Code stehen, nach dem Muster Aufgabe → Denkfragen → Lösung. Entweder im Tab „Lösungen“ oder direkt im jeweiligen Tab am Ende des Schritts, dann zugeklappt (z. B. Tab „ESP: WLAN-Gerüst“). Wo Lösungen stehen, steht ein KI-Hinweis. Code wird **nie direkt in Projektdateien** (`firmware/src/`, `src/`, `app/`, `tests/`) geschrieben, das machen wir selbst.

## Wo was liegt

- **Schritt-für-Schritt-Anleitung bis zum Steckbrett-Test** (geteiltes Dokument, wird live abgehakt): https://claude.ai/artifact/VF2CSYPnMURGRm9Kiv6B5n
  Das ist ein Claude-Docs-Dokument. Lesen und bearbeiten nur über den Claude-Docs-Connector (nicht per Web-Fetch). Zugriff nur, wenn Cedric es geteilt hat.
- **Plan WLAN-Accesspoint mit Webseite (für Einsteiger, Bausteine, Bibliotheken, Reihenfolge):** `docs/plan-wlan.md`. Bei Änderungen am Vorgehen dort mitpflegen.
- **Verdrahtungsplan:** `docs/verdrahtung.drawio.svg` (SVG-Bild mit eingebettetem draw.io-Modell im Attribut `content`; wird in VS Code mit der Erweiterung „Draw.io Integration“ bearbeitet). Beim Ändern Bild und Modell konsistent halten.
- Ausführliche Projektnotizen liegen in Cedrics Obsidian-Vault (nicht im Repo). Das Wichtigste daraus steht hier.

## Projekt in Kürze

Hausnotruf-Demonstrator: Ein Beschleunigungssensor in einer Puppe erkennt Stürze. Der ESP32 spannt ein eigenes WLAN auf und zeigt auf einer Webseite (Handy/Laptop der Besucher) einen Countdown mit Ansage. Zweimal aufs Gerät tippen = „Mir geht's gut“ (Abbruch), sonst „Notruf ausgelöst“ (simuliert). Am Stand versuchen Besucher, Fehlalarme auszulösen.

- Prüfungsleistung, 40 % der Modulnote. Präsentation: SemCon, **Fr 22.01.2027, 11:00–14:30**, TechCampus Foyer.
- Pflicht im Code: Klassenhierarchie mit Polymorphie, Smart Pointer, STL-Container, Tests (`ctest`), CMake (Bibliothek + App + Tests).
- Umfang bewusst klein halten (wir schreiben alles selbst).

## Hardware

- **ESP32-C3 SuperMini** (USB-C direkt am Chip, kein USB-Seriell-Chip, kein Akku; LED GPIO8, BOOT-Taste GPIO9)
- **ADXL345** (GY-291-Modul), I²C, Messbereich **±16 g** (Standard ±2 g schneidet den Aufprall ab)
- Keine weitere Hardware (Powerbank für kabellosen Betrieb: beim Prof klären). Gelötet und gedruckt wird im Maker Space der experimenta.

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
ADXL345 ──I²C──► ESP32-C3: Erkennung, Countdown, Webserver ──WLAN (eigener Accesspoint)──► Browser: Anzeige, Ton
                    └──USB (nur Entwicklung)──► PC: Aufzeichnen, Tests mit CMake/ctest
```

- **Am Stand läuft alles auf dem ESP32** (Entscheidung 10.12.2026 nach Input vom Prof): SoftAP mit eigenem WLAN (z. B. „Sturzerkennung“), Webseite unter `192.168.4.1`. Reichweite nur dieses WLAN, kein Internet, kein Router nötig.
- **Bibliothek `sturz`** (Erkennung, `Alarmablauf`) in reinem Standard-C++, ohne Arduino-Abhängigkeiten (kein `millis()`, `Serial`, `Wire` darin; Zeit kommt als Parameter). Sie wird zweimal gebaut: in der Firmware (PlatformIO) und auf dem PC (CMake, `ctest` mit Dateien aus `data/`). So bleiben die Pflichtteile erfüllt und Tests laufen ohne Hardware.
- **Firmware (`firmware/`):** dünne Schicht drumherum: Sensor lesen → Bibliothek → Webseite per WebSocket. Webseite (HTML/JS) liegt im Flash (LittleFS, `firmware/data/`, hochladen mit `pio run -t uploadfs`).
- **PC-Programm:** Tests und Abspielen aufgezeichneter Dateien. Optional Aufzeichnen über USB-Seriell.
- Browser spielt Ton erst nach einer Berührung der Seite ab → „Start“-Knopf auf der Webseite.

Zeilenformat (aufgezeichnete Dateien in `data/` und USB-Ausgabe der Firmware beim Aufzeichnen):

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g |
| `T;<millis>` | Doppeltippen erkannt |

Geplante Klassen (nur Skizze): `Messquelle` (`SensorQuelle` auf dem ESP, `DateiQuelle` auf dem PC), `Erkennungsverfahren` (`AufprallErkennung`, `PhasenErkennung`, später `LageErkennung`), `Benachrichtigung` (`WebMeldung` auf dem ESP, `Protokoll`, `KonsolenMeldung` auf dem PC). Vorschlag: Zustandsautomat als eigene Klasse `Alarmablauf` in der Bibliothek (testbar), `main` bzw. `loop()` nur Quelle wählen, Objekte erzeugen, Schleife. Klassen mit Arduino-Abhängigkeit (`SensorQuelle`, `WebMeldung`) liegen in der Firmware, nicht in der Bibliothek.

**UML (Klassen- und Zustandsdiagramm, Mermaid):** `docs/architektur.md`. Beim Ändern der Klassen dort mitpflegen.

Hauptschleife: Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren. Zustände: Überwachen → (Sturz) Countdown 10 s → (`T` nach Sperrzeit) Abgebrochen bzw. (Zeit um) Notruf → zurück auf Überwachen. Zeitbasis = `millis` aus den Messwerten, nicht eine Uhr in der Bibliothek (Dateien verhalten sich wie live, Tests ohne Warten).

Erkennung: Sturz = Fallen (|a| < ~0,5 g) → Aufprall (> ~2,5 g, innerhalb ~0,5 s) → Liegen (~1 g, Lage gekippt). Nach erkanntem Sturz `T`-Zeilen ca. 2 s ignorieren (Nachfedern sieht wie Doppeltippen aus).

## Ordnerstruktur

| Ordner | Inhalt |
|---|---|
| `include/sturz/`, `src/` | Bibliothek `sturz` (Header bzw. Quellen), eingebunden als `#include "sturz/..."` |
| `app/` | Hauptprogramm |
| `tests/` | Testprogramm (`ctest`) |
| `firmware/` | eigenes PlatformIO-Projekt, **nicht** Teil des CMake-Builds; bindet die Bibliothek `sturz` mit ein (wie genau, z. B. `lib_extra_dirs` / `library.json`, noch offen) |
| `firmware/data/` | Webseite (HTML/JS) für LittleFS |
| `data/` | aufgezeichnete Szenarien im Zeilenformat (für Tests und App) |
| `hardware/gehaeuse/`, `hardware/platine/` | CAD/.stl fürs Gehäuse, Lochraster-Skizzen |
| `docs/` | Schaltplan, Doku, Poster |

`build/` und `firmware/.pio/` sind in `.gitignore`. `.gitkeep`-Dateien halten leere Ordner im Repo und können weg, sobald etwas drinliegt.

## Bewusste Entscheidungen (nicht neu aufrollen ohne Grund)

- **Seit 10.12.2026:** Logik und Webseite laufen auf dem ESP32 als WLAN-Accesspoint (Input vom Prof). Ersetzt die frühere Entscheidung „Logik auf dem PC, USB-Kabel statt Funk“.
- Logik trotzdem als Standard-C++-Bibliothek, die auch auf dem PC mit CMake/`ctest` läuft (Pflichtteile, Tests ohne Hardware).
- Kein Free-Fall-Interrupt für die Erkennung (die soll im eigenen C++-Code stecken). Interrupt nur fürs Doppeltippen.
- VS Code mit PlatformIO (Firmware) und CMake Tools (PC, Tests).

## Offene Punkte

- Beim Prof klären: Reicht es, wenn die Bibliothek per CMake/`ctest` auf dem PC getestet wird, aber am Stand auf dem ESP läuft? Zählt die Firmware als „App“ oder braucht es eine App im CMake-Build? Ist HTML/JS für die Webseite okay? Powerbank erlaubt?
- WLAN-Reichweite des SuperMini früh testen (Antenne bei manchen Chargen schwach; oft hilft eine *niedrigere* Sendeleistung). Im Foyer ist das 2,4-GHz-Band voll.
- Was genau zählt als KI-Nutzung?
- Windows braucht für die PC-Tests einen eigenen Compiler (MSVC oder MinGW).

## Windows (Svea)

- Kein Treiber nötig (SuperMini meldet sich als Standard-USB-Seriell-Gerät). Port heißt `COMx`, siehe Geräte-Manager.
- Keine Umlaute oder Leerzeichen im Projektpfad (PlatformIO).
- Nur ein Programm darf den COM-Port gleichzeitig offen haben.
