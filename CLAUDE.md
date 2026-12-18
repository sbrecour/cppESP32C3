# CLAUDE.md – Sturzerkennung (C++-Projekt, SemCon WS 2026/27)

Kontext für Claude Code. Gilt für alle im Team (Cedric unter Linux, Svea unter Windows).

## Wichtigste Regel: keine ganzen Funktionen oder Gerüste schreiben

Stand 10.12.2026, mit dem Prof abgesprochen (vorher: KI nur zur Recherche). Der KI-Einsatz wird in der Doku offengelegt, die Prompts kommen in den Anhang.

- **Erlaubt in Projektdateien** (`firmware/src/`, `src/`, `app/`, `tests/`): kleine Code-Stücke direkt einfügen oder ändern, z. B. einzelne Zeilen, ein paar Zeilen innerhalb einer bestehenden Funktion, Korrekturen bei der Fehlersuche, `#include`s, Konstanten.
- **Nicht erlaubt:** ganze Funktionen, ganze Klassen, ganze Dateien oder Code-Gerüste (z. B. eine komplette `main.cpp` mit `setup()`/`loop()`) schreiben oder vervollständigen. Die Struktur und die Funktionen schreiben wir selbst.
- **Ausnahme nur nach ausdrücklichem Go** (Entscheidung Cedric, 10.12.2026): Eine ganze Datei, Funktion oder ein Gerüst darf die KI schreiben, wenn jemand aus dem Team im Chat ausdrücklich dafür das Go gibt, jeweils für genau diese Datei oder Funktion. Das Go gilt nicht für spätere Dateien. Ohne Go: nicht schreiben, sondern nachfragen. Solche Stellen kommen in die Offenlegung des KI-Einsatzes.
- Im Zweifel (wird das schon eine ganze Funktion?): fragen, statt zu schreiben.
- Weiterhin erlaubt: Konzepte und Fehlermeldungen erklären, auf Doku und Beispiele verweisen, Konfiguration (`platformio.ini`, `CMakeLists.txt`) erklären und anpassen, Notizen und Pläne pflegen, bauen, hochladen und testen.
- **Ausnahme Anleitung (Entscheidung Cedric, 02.12.2026, erweitert 10.12.2026):** Im geteilten Dokument dürfen vollständige Lösungen mit Code stehen, nach dem Muster Aufgabe → Denkfragen → Lösung. Entweder im Tab „Lösungen“ oder direkt im jeweiligen Tab am Ende des Schritts, dann zugeklappt (z. B. Tab „ESP: WLAN-Gerüst“). Wo Lösungen stehen, steht ein KI-Hinweis. Diese Lösungen tippen wir selbst in die Projektdateien, sie werden nicht von der KI dorthin kopiert.
- **Ausnahme Werkzeug „Aufnahme“ (Entscheidung 15.12.2026):** Das PC-Werkzeug in `werkzeuge/aufnahme/` (seriellen Port lesen, Aufnahmen in `data/` speichern) darf die KI weitgehend schreiben. Es wird nicht abgegeben und liegt außerhalb von `src/`, `app/` und dem CMake-Build. Mit dem Prof am 17.12.2026 besprochen. Kommt in die Offenlegung des KI-Einsatzes.
- **Ausnahme PC-App (Entscheidung 15.12.2026):** Die App in `app/` (`ConsoleNotifier`, `main.cpp`) darf die KI schreiben. Sie dient dazu, dass wir beide ohne Hardware entwickeln können (Aufnahmen aus `data/` durch die Bibliothek abspielen). Ob sie abgegeben wird, ist offen (eher nicht). Wird sie abgegeben, steht sie in der Offenlegung des KI-Einsatzes.

## Wo was liegt

- **Schritt-für-Schritt-Anleitung bis zum Steckbrett-Test** (geteiltes Dokument, wird live abgehakt): https://claude.ai/artifact/VF2CSYPnMURGRm9Kiv6B5n
  Das ist ein Claude-Docs-Dokument. Lesen und bearbeiten nur über den Claude-Docs-Connector (nicht per Web-Fetch). Zugriff nur, wenn Cedric es geteilt hat.
- **Plan WLAN-Accesspoint mit Webseite (für Einsteiger, Bausteine, Bibliotheken, Reihenfolge):** `docs/plan-wlan.md`. Bei Änderungen am Vorgehen dort mitpflegen.
- **Plan Code-Aufbau (Klassen, Vorlesungsbezug W02–W08, Tests, Arbeitspakete, Zeitplan bis zur Abgabe):** `docs/plan-code.md`. Bei Änderungen an Klassen oder Reihenfolge dort mitpflegen.
- **Arbeitspakete** (geteiltes Dokument mit Wer-Auswahl und Checklisten): https://claude.ai/artifact/BoxCE2D61cZRVkFvshDLBB
  Ebenfalls ein Claude-Docs-Dokument: nur über den Claude-Docs-Connector lesen und bearbeiten.
  Tabs seit 18.12.2026:
  - „Übersicht“: alle Pakete als Tabellen (Paket, Thema, Wer, Stand, Braucht) und die Termine. „Stand“ von Hand pflegen.
  - „AP: Bibliothek“ (AP1–AP10, die Anleitungen AP1–AP4 als Unter-Tabs), „F: Firmware (Cedric)“ (F1–F5), „W: Webseite (Svea)“ (W1–W5): je Paket Wer, Ziel, Checkliste.
  - „Fragen: Svea ↔ Cedric“ und „Notizen und Entscheidungen“ (Regeln, Entscheidungs-Tabelle, Infos von Herrn Graf, To-Dos, Archiv der Aufnahmen vom 15.12.).
- **Fragen untereinander:** Tab „Fragen: Svea ↔ Cedric“ im selben Dokument (https://claude.ai/artifact/BoxCE2D61cZRVkFvshDLBB#8545ce7c-1986). Abschnitte „An Cedric“, „An Svea“ und „Gemeinsam klären“, je Frage Datum, Bezug (AP/F/W) und Frage, die Antwort eingerückt darunter, beantwortet = abhaken. Entscheidungen daraus zusätzlich im Tab „Notizen und Entscheidungen“ eintragen, Grundsätzliches auch hier. Offene Fragen an die andere Person dort eintragen statt nur im Chat.
- **Verdrahtungsplan:** `docs/verdrahtung.drawio.svg` (SVG-Bild mit eingebettetem draw.io-Modell im Attribut `content`; wird in VS Code mit der Erweiterung „Draw.io Integration“ bearbeitet). Beim Ändern Bild und Modell konsistent halten.
- Ausführliche Projektnotizen liegen in Cedrics Obsidian-Vault (nicht im Repo). Das Wichtigste daraus steht hier.

## Projekt in Kürze

Hausnotruf-Demonstrator: Ein Beschleunigungssensor in einer Puppe erkennt Stürze. Der ESP32 spannt ein eigenes WLAN auf und zeigt auf einer Webseite (Handy/Laptop der Besucher) einen Countdown mit Ansage. Zweimal aufs Gerät tippen = „Mir geht's gut“ (Abbruch), sonst „Notruf ausgelöst“ (simuliert). Am Stand versuchen Besucher, Fehlalarme auszulösen.

- Prüfungsleistung, 40 % der Modulnote. Präsentation: SemCon, **Fr 22.01.2027, 11:00–14:30**, TechCampus Foyer.
- Pflicht im Code (Stand 17.12.2026): Vererbung und Polymorphie, dazu 2 bis 3 programmatische Tests (laufen auf dem ESP, Tab „Testen“ auf der Webseite). Smart Pointer und STL-Container sind keine Pflicht mehr. Ob CMake/`ctest` noch abgegeben wird, ist offen.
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
| INT1, INT2 | nicht angeschlossen (Doppeltippen wird per I²C abgefragt, Entscheidung 15.12.2026) |

Nicht GPIO8/9 für I²C. Im Code `Wire.begin(6, 7)`.

PlatformIO: `board = esp32-c3-devkitm-1`, `build_flags = -DARDUINO_USB_MODE=1 -DARDUINO_USB_CDC_ON_BOOT=1` (sonst kommt `Serial` nicht über USB).

## Aufbau

```
ADXL345 ──I²C──► ESP32-C3: Erkennung, Countdown, Webserver ──WLAN (eigener Accesspoint)──► Browser: Anzeige, Ton
                    └──USB (nur Entwicklung)──► PC: Aufzeichnen, Tests mit CMake/ctest
```

- **Am Stand läuft alles auf dem ESP32** (Entscheidung 10.12.2026 nach Input vom Prof): SoftAP mit eigenem WLAN (z. B. „Sturzerkennung“), Webseite unter `192.168.4.1`. Reichweite nur dieses WLAN, kein Internet, kein Router nötig.
- **Bibliothek `fall`** (Erkennung, `AlarmSequence`) in reinem Standard-C++, ohne Arduino-Abhängigkeiten (kein `millis()`, `Serial`, `Wire` darin; Zeit kommt als Parameter). Sie wird zweimal gebaut: in der Firmware (PlatformIO) und auf dem PC (CMake, `ctest` mit Dateien aus `data/`). So bleiben die Pflichtteile erfüllt und Tests laufen ohne Hardware.
- **Firmware (`firmware/`):** dünne Schicht drumherum: Sensor lesen → Bibliothek → Webseite per WebSocket. Webseite (HTML/JS) liegt im Flash (LittleFS, `firmware/data/`, hochladen mit `pio run -t uploadfs`).
- **Abgabe (Entscheidung 15.12.2026):** Bibliothek `fall` + Tests (CMake/`ctest`). Aufgezeichnete Dateien laufen in `test_files` über `FileSource`.
- **PC-App (`app/`, mit KI geschrieben):** spielt Aufnahmen aus `data/` durch die Bibliothek ab und zeigt die Zustandswechsel auf der Konsole (`ConsoleNotifier`). Damit können wir beide ohne Hardware entwickeln. Ob sie abgegeben wird, ist offen (eher nicht).
- **Werkzeug `werkzeuge/aufnahme/`** (nicht abgegeben, nicht im CMake-Build): liest den seriellen Port und speichert Aufnahmen als `data/<szenario>_<nr>.txt`.
- Browser spielt Ton erst nach einer Berührung der Seite ab → „Start“-Knopf auf der Webseite.

Zeilenformat (aufgezeichnete Dateien in `data/` und USB-Ausgabe der Firmware beim Aufzeichnen):

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g |
| `T;<millis>` | Doppeltippen erkannt |

Geplante Klassen (nur Skizze): `Source` (`SensorSource` auf dem ESP, `FileSource` auf dem PC), `Detector` (`ImpactDetector`, `PhaseDetector`, später `OrientationDetector`), `Notifier` (`WebNotifier` auf dem ESP, `Log` in der Bibliothek, `ConsoleNotifier` in der App). Zustandsautomat als eigene Klasse `AlarmSequence` in der Bibliothek (testbar), `loop()` nur Objekte erzeugen und Schleife. Die Fabrikfunktion „Verfahren aus Name“ liegt in der Bibliothek. `FileSource` bleibt in der Bibliothek (reines Standard-C++, `test_files` braucht sie). Klassen mit Arduino-Abhängigkeit (`SensorSource`, `WebNotifier`) liegen in der Firmware, nicht in der Bibliothek. Details: `docs/plan-code.md`.

**UML (Klassen- und Zustandsdiagramm, Mermaid):** `docs/architektur.md`. Beim Ändern der Klassen dort mitpflegen.

Hauptschleife: Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren. Zustände: Überwachen → (Sturz) Countdown 10 s → (`T` nach Sperrzeit) Abgebrochen bzw. (Zeit um) Notruf → zurück auf Überwachen. Zeitbasis = `millis` aus den Messwerten, nicht eine Uhr in der Bibliothek (Dateien verhalten sich wie live, Tests ohne Warten).

Erkennung: Sturz = Fallen (|a| < ~0,5 g) → Aufprall (> ~2,5 g, innerhalb ~0,5 s) → Liegen (~1 g, Lage gekippt). Nach erkanntem Sturz `T`-Zeilen ca. 2 s ignorieren (Nachfedern sieht wie Doppeltippen aus).

## Ordnerstruktur

| Ordner | Inhalt |
|---|---|
| `include/fall/`, `src/` | Bibliothek `fall` (Header bzw. Quellen), eingebunden als `#include "fall/..."` |
| `app/` | PC-App zum Abspielen der Aufnahmen ohne Hardware (mit KI geschrieben, Abgabe offen, eher nicht) |
| `werkzeuge/aufnahme/` | PC-Werkzeug zum Speichern der Aufnahmen, nicht abgegeben, nicht im CMake-Build. Liegt nur auf dem Branch `werkzeug/aufnahme`, nicht auf `main` |
| `tests/` | Testprogramm (`ctest`) |
| `firmware/` | eigenes PlatformIO-Projekt, **nicht** Teil des CMake-Builds; bindet die Bibliothek `fall` über `library.json` im Hauptordner und `lib_deps = fall=symlink://../` ein; Env `check` baut den Prüf-Sketch `firmware/check/main.cpp` (ESP-Check nach jedem AP) |
| `firmware/data/` | Webseite (HTML/JS) für LittleFS |
| `data/` | aufgezeichnete Szenarien im Zeilenformat (für Tests und App) |
| `hardware/gehaeuse/`, `hardware/platine/` | CAD/.stl fürs Gehäuse, Lochraster-Skizzen |
| `docs/` | Schaltplan, Doku, Poster |

`build/` und `firmware/.pio/` sind in `.gitignore`. `.gitkeep`-Dateien halten leere Ordner im Repo und können weg, sobald etwas drinliegt.

## Git-Ablauf (seit 15.12.2026)

- `main` bleibt lauffähig. Pro Aufgabe ein kurzlebiger Branch (z. B. `esp/aufzeichnen`, `werkzeug/aufnahme`, `daten/aufnahmen-1`, `sturz/ap1-geruest`, `sturz/ap2-zeile`), Merge per Pull Request mit kurzem Review.
- Nicht direkt auf `main` pushen.
- `esp/wlan-geruest` ist ein Versuch (Accesspoint, LittleFS-Webseite, WebSocket, 8,5 dBm) und bleibt als Nachschlagewerk. Er war schon auf `main` gelandet und wurde per PR #1 dort wieder zurückgenommen (Doku blieb). Die WLAN-Teile kommen später gezielt in einen neuen Branch `esp/firmware` (von `main`).
- **Dauerhafte Branches, nicht nach `main` mergen und nicht löschen** (Entscheidung 15.12.2026, gehören nicht zur Abgabe):
  - `esp/wlan-geruest`: WLAN-Versuch, Nachschlagewerk
  - `esp/aufzeichnen`: Firmware zum Aufzeichnen (M/T-Zeilen über USB)
  - `werkzeug/aufnahme`: PC-Werkzeug zum Speichern der Aufnahmen (Python, KI). PR #3 dazu bewusst geschlossen.
- Die **Aufnahmen** selbst gehören auf `main` (`data/`, gebraucht von `test_files`): über einen Branch `daten/…` von `main` per PR, ohne Firmware und Werkzeug.

## Bewusste Entscheidungen (nicht neu aufrollen ohne Grund)

- **Seit 10.12.2026:** Logik und Webseite laufen auf dem ESP32 als WLAN-Accesspoint (Input vom Prof). Ersetzt die frühere Entscheidung „Logik auf dem PC, USB-Kabel statt Funk“.
- Logik trotzdem als Standard-C++-Bibliothek, die auch auf dem PC mit CMake/`ctest` läuft (Pflichtteile, Tests ohne Hardware).
- Kein Free-Fall-Interrupt für die Erkennung (die soll im eigenen C++-Code stecken). Der Sensor erkennt nur das Doppeltippen selbst.
- **Seit 15.12.2026:** Gar kein Interrupt-Pin. Das Doppeltippen wird alle 10 ms über den I²C-Bus aus dem Interrupt-Register des ADXL345 gelesen (`INT_SOURCE`, Bit 5; Lesen löscht die Meldung). Grund: INT1 kam am Steckbrett nicht an GPIO5 an, der Sensor selbst meldete korrekt. Das Ereignis bleibt im Register, bis es gelesen wird, es geht also nichts verloren. INT1/INT2 bleiben unbeschaltet.
- **Seit 17.12.2026:** CLion für Bibliothek und Tests (CMake-Projekt im Hauptordner, wir kennen IntelliJ). Firmware weiter mit PlatformIO (VS Code oder `pio` im Terminal).
- **Seit 15.12.2026:** Abgabe = Bibliothek + Tests. PC-App mit KI zum Entwickeln ohne Hardware, Abgabe offen (eher nicht). Fabrik in der Bibliothek, `FileSource` bleibt in der Bibliothek. Aufnahme-Werkzeug mit viel KI in `werkzeuge/aufnahme/`, nicht abgegeben.
- **Seit 17.12.2026:** Cedric macht die Firmware und hat den ESP (F1–F5), Svea macht die Webseite (W1–W5, darf laut Herrn Graf mit KI entstehen, KI-Einsatz mit Modell dokumentieren). Verbunden sind beide nur über die WebSocket-Nachrichten in `docs/plan-wlan.md`, Abschnitt 5; Änderungen daran nur gemeinsam.
- **Seit 17.12.2026 (Gespräch mit Herrn Graf, eingetragen von Svea):** Pflicht sind nur noch Vererbung und Polymorphie; STL-Container und Smart Pointer sind keine Pflicht mehr. Tests laufen auf dem ESP, als eigener Tab „Testen“ auf der Webseite mit festen Daten; 2 bis 3 programmatische Tests reichen. Die Bibliothek auf dem PC zu bauen ist damit nicht mehr richtig nötig. Die Webseite darf weitgehend mit KI entstehen, der Fokus liegt auf C++ und Verständnis; dafür KI-Modell bzw. Sprachmodell in der Doku angeben. Die Bibliothek fand er gut. Er weiß, wie wir mit dem geteilten Dokument und den Lösungen arbeiten (Mail damit erledigt).

## Offene Punkte

- Gehört CMake/`ctest` noch zur Abgabe, oder nur noch für uns (seit 17.12. laufen die Tests auf dem ESP)? Muss die App mit abgegeben werden? Powerbank erlaubt?
- Folge vom 17.12. gemeinsam entscheiden: `docs/plan-code.md` und die AP-Anleitungen planen die Tests noch mit CMake/`ctest` (`test_line`, `test_files`, `test_detector`). Auf Tests auf dem ESP umstellen?
- Für AP1: (1) Abgebrochen → Überwachen sofort oder beim nächsten Messwert? (2) Was heißt `false` bei „nächste Zeile“ für `SensorSource` (Sensor endet nie)? (3) Fabrik in der Bibliothek in den Headern festhalten.
- WLAN-Reichweite des SuperMini früh testen (Antenne bei manchen Chargen schwach; oft hilft eine *niedrigere* Sendeleistung). Im Foyer ist das 2,4-GHz-Band voll.
- Was genau zählt als KI-Nutzung?
- Foliensätze W09–W11 fehlen noch (laut Semesterplan: Smart Pointer II, STL, Projektstruktur & Tests). Cedric sieht in ILIAS nach. Danach Tests, CMake und STL-Teil in `docs/plan-code.md` abgleichen.
- Abgabe (Code, Doku, Poster) vermutlich **Fr 08.01.2027, 12:00** („Freitag vor Woche 14“), in ILIAS bestätigen.

## Windows (Svea)

- CLion bringt CMake und einen Compiler mit: Toolchain „MinGW (bundled)“ (*Settings → Build, Execution, Deployment → Toolchains*). Nichts extra installieren.
- `.gitattributes` hält `data/*.txt` und `tests/daten/*.txt` auch unter Windows auf LF.
- Kein Treiber nötig (SuperMini meldet sich als Standard-USB-Seriell-Gerät). Port heißt `COMx`, siehe Geräte-Manager.
- Keine Umlaute oder Leerzeichen im Projektpfad (PlatformIO).
- Nur ein Programm darf den COM-Port gleichzeitig offen haben.
