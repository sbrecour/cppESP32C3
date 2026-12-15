# Sturzerkennung – „Hilfe, ich bin gestürzt!“

C++-Projekt für die SemCon (Einführung in C++, WS 2026/27).
Ein Sensor in einer Puppe erkennt Stürze. Der ESP32 macht ein eigenes WLAN auf
und zeigt Countdown und Alarm auf einer Webseite (Handy der Besucher). Zweimal aufs
Gerät tippen bricht ab, sonst wird ein (simulierter) Notruf ausgelöst.

> Stand: Planung, noch kein Code.

- **Anleitung bis zum Steckbrett-Test:** [geteiltes Dokument](https://claude.ai/artifact/VF2CSYPnMURGRm9Kiv6B5n)
- **Plan WLAN-Accesspoint mit Webseite:** [docs/plan-wlan.md](docs/plan-wlan.md)
- **Kontext für Claude Code** (Plan, Entscheidungen, Regeln): [CLAUDE.md](CLAUDE.md)

## Hardware

- ESP32-C3 SuperMini
- ADXL345 (Beschleunigungssensor, I²C, Messbereich ±16 g)

| ADXL345 | SuperMini |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO6 |
| SCL | GPIO7 |
| INT1, INT2 | nicht angeschlossen (Doppeltippen wird per I²C abgefragt) |

Nicht GPIO8/9 für I²C nehmen (LED, BOOT-Taste). Im Code `Wire.begin(6, 7)`.

![Verdrahtungsplan](docs/verdrahtung.drawio.svg)

Bearbeiten: in VS Code mit der Erweiterung *Draw.io Integration* oder auf [app.diagrams.net](https://app.diagrams.net).

## Aufbau

```
ADXL345 ──I²C──► ESP32-C3: Erkennung, Alarm, Webserver ──WLAN──► Browser: Anzeige, Ton
                     └──USB (nur Entwicklung)──► PC: Aufzeichnen, Tests
```

Die Bibliothek `sturz` (Standard-C++) läuft auf dem ESP32 und wird auf dem PC
mit CMake/`ctest` getestet. Details: [docs/plan-wlan.md](docs/plan-wlan.md).

Aufgezeichnete Messwerte (und die USB-Ausgabe beim Aufzeichnen) als Textzeilen:

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g |
| `T;<millis>` | Doppeltippen (Abbruch des Alarms) |

Aufzeichnungen in `data/` haben dasselbe Format.

Klassen- und Zustandsdiagramm: [docs/architektur.md](docs/architektur.md)

## Ordner

```
firmware/       PlatformIO-Projekt (ESP32), Webseite in firmware/data/
include/sturz/  Header der Bibliothek
src/            Bibliothek
app/            PC-Programm (Abspielen aufgezeichneter Dateien, falls nötig)
tests/          Tests (ctest)
data/           aufgezeichnete Szenarien
hardware/       Gehäuse (CAD, .stl) und Platine
docs/           Schaltplan, Doku, Poster
```

`firmware/` ist ein eigenes PlatformIO-Projekt und gehört nicht zum CMake-Build.

## Bauen

Firmware (`firmware/platformio.ini`):

```ini
board = esp32-c3-devkitm-1
build_flags =
    -DARDUINO_USB_MODE=1
    -DARDUINO_USB_CDC_ON_BOOT=1
```

PC-Programm:

```bash
cmake -B build
cmake --build build
ctest --test-dir build
```
