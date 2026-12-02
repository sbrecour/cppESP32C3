# Sturzerkennung – „Hilfe, ich bin gestürzt!“

C++-Projekt für die SemCon (Einführung in C++, WS 2026/27).
Ein Sensor in einer Puppe erkennt Stürze, der PC schlägt Alarm. Zweimal aufs
Gerät tippen bricht ab, sonst wird ein (simulierter) Notruf ausgelöst.

> Stand: Planung, noch kein Code.

- **Anleitung bis zum Steckbrett-Test:** [geteiltes Dokument](https://claude.ai/artifact/VF2CSYPnMURGRm9Kiv6B5n)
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
| INT1 | GPIO5 |

Nicht GPIO8/9 für I²C nehmen (LED, BOOT-Taste). Im Code `Wire.begin(6, 7)`.

![Verdrahtungsplan](docs/verdrahtung.drawio.svg)

Bearbeiten: in VS Code mit der Erweiterung *Draw.io Integration* oder auf [app.diagrams.net](https://app.diagrams.net).

## Aufbau

```
ADXL345 ──I²C──► ESP32-C3 ──USB──► PC: Erkennung, Alarm, Anzeige, Tests
```

Der ESP32 schickt nur Textzeilen, die ganze Logik läuft auf dem PC:

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g |
| `T;<millis>` | Doppeltippen (Abbruch des Alarms) |

Aufzeichnungen in `data/` haben dasselbe Format.

Aufbau des PC-Programms (Klassen- und Zustandsdiagramm): [docs/architektur.md](docs/architektur.md)

## Ordner

```
firmware/       PlatformIO-Projekt (ESP32)
include/sturz/  Header der Bibliothek
src/            Bibliothek
app/            Hauptprogramm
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
