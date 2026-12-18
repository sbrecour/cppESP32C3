# Architektur (Firmware mit Webseite + PC-Tests)

Skizze zur Orientierung, kein fester Entwurf. Namen und Details legen wir beim Programmieren fest.

**Seit 10.12.2026:** Am Stand läuft alles auf dem ESP32 (WLAN-Accesspoint, Webseite). Die Bibliothek `fall` bleibt reines Standard-C++ und wird zusätzlich auf dem PC mit CMake/`ctest` gebaut.

## Grundidee

`loop()` (ESP) bzw. `main` (PC) ist eine Schleife: **Messwert/Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren.**
Drei austauschbare Rollen (Polymorphie), die Schleife kennt nur die Oberklassen:

| Rolle | Frage | Varianten |
|---|---|---|
| `Source` | Was ist der nächste Messwert? | `SensorSource` (ESP, ADXL345 live), `FileSource` (PC, Aufnahme aus `data/`) |
| `Detector` | Ist das gerade ein Sturz? | `ImpactDetector`, `PhaseDetector`, später `OrientationDetector` |
| `Notifier` | Wem sage ich, was passiert ist? | `WebNotifier` (ESP, WebSocket an den Browser), `ConsoleNotifier` (PC), `Log` |

## Klassendiagramm

```mermaid
classDiagram
    direction LR

    class Measurement {
        <<struct>>
        +time_ms unsigned long
        +ax, ay, az double
        +magnitude() double
    }
    class Line {
        <<struct>>
        +type LineType
        +measurement Measurement
    }
    class State {
        <<enumeration>>
        Monitoring
        Countdown
        Cancelled
        EmergencyCall
    }
    class parseLine {
        <<freie Funktion>>
        +parseLine(text) Line
    }
    class createDetector {
        <<Fabrik>>
        +createDetector(name) unique_ptr~Detector~
    }

    class Source {
        <<abstract>>
        +nextLine(Line&) bool
    }
    class SensorSource
    class FileSource {
        -file ifstream
    }
    Source <|-- SensorSource
    Source <|-- FileSource

    class Detector {
        <<abstract>>
        +process(Measurement) bool
        +reset()
        +name() string
    }
    class ImpactDetector {
        -threshold_g double
    }
    class PhaseDetector {
        -phase Phase
        -fall_g, impact_g double
        -window_ms unsigned long
    }
    class OrientationDetector
    Detector <|-- ImpactDetector
    Detector <|-- PhaseDetector
    PhaseDetector <|-- OrientationDetector
    createDetector ..> Detector : erzeugt

    class Notifier {
        <<abstract>>
        +stateChanged(State, time_ms, detector)
    }
    class WebNotifier
    class ConsoleNotifier
    class Log {
        -entryList vector~Entry~
        +entries() vector~Entry~
    }
    Notifier <|-- WebNotifier
    Notifier <|-- ConsoleNotifier
    Notifier <|-- Log

    class AlarmSequence {
        -current State
        -fallTime_ms unsigned long
        -countdown_ms, lockout_ms unsigned long
        +measurement(Measurement)
        +doubleTap(time_ms)
        +reset()
        +state() State
        +remaining_ms(now_ms) unsigned long
    }
    AlarmSequence *-- "1" Detector : unique_ptr
    AlarmSequence *-- "1..*" Notifier : vector von unique_ptr
    AlarmSequence --> State
    AlarmSequence ..> Measurement
    FileSource ..> parseLine

    class main {
        <<firmware loop() / app/main.cpp>>
    }
    main *-- "1" Source : unique_ptr
    main *-- "1" AlarmSequence
    main ..> createDetector
```

Stand 16.12.2026: abgeglichen mit den Headern aus AP1. Attribute heißen `current` und `entryList`, weil C++ kein Attribut mit demselben Namen wie eine Methode erlaubt. `OrientationDetector` ist eine Ausbaustufe. `SensorSource` und `WebNotifier` brauchen Arduino-Bibliotheken und liegen deshalb in `firmware/`, alle anderen Klassen in der Bibliothek. Die Ansage (Ton) macht der Browser.

**Vorschlag `AlarmSequence`:** Den Zustandsautomaten in eine eigene Klasse der Bibliothek stecken statt direkt in `main`. Dann lassen sich Countdown und Sperrzeit mit `ctest` prüfen, und `main` bleibt kurz.

## Zustandsdiagramm (AlarmSequence)

```mermaid
stateDiagram-v2
    [*] --> Monitoring
    Monitoring --> Countdown : Detector meldet Sturz
    Countdown --> Countdown : T-Zeile in den ersten ca. 2 s (ignoriert, Nachfedern)
    Countdown --> Cancelled : T-Zeile nach der Sperrzeit
    Countdown --> EmergencyCall : Countdown (10 s) abgelaufen
    Cancelled --> Monitoring : protokolliert als Fehlalarm
    EmergencyCall --> Monitoring : Reset am Stand (Knopf auf der Webseite)
```

- **Monitoring:** Messwerte gehen ans Detector, `T`-Zeilen werden ignoriert.
- **Countdown:** Messwerte sind egal, nur `T`-Zeilen zählen (nach der Sperrzeit).

**Zeitbasis:** Countdown und Sperrzeit mit dem `millis`-Wert aus den Messwerten rechnen; die Bibliothek ruft selbst keine Uhr auf. Dann verhält sich eine Datei auf dem PC wie live, und Tests laufen ohne Warten.

## Wo was liegt

| Ort | Inhalt |
|---|---|
| `include/fall/`, `src/` | Bibliothek: alle Klassen ohne Arduino-Abhängigkeit und das Zerlegen einer Zeile |
| `firmware/src/` | `SensorSource`, `WebNotifier`, Accesspoint, Webserver, `setup()`/`loop()` |
| `firmware/data/` | Webseite (HTML/JS), per LittleFS im Flash |
| `app/main.cpp` | PC: Datei abspielen, Objekte erzeugen, Schleife |
| `tests/` | dieselbe Bibliothek mit `FileSource` und Dateien aus `data/` |

## Reihenfolge beim Bauen

1. Zeile zerlegen + Tests
2. `FileSource`, `ImpactDetector`
3. `AlarmSequence` mit `ConsoleNotifier` (PC)
4. Firmware: Accesspoint + einfache Webseite (früh, wegen WLAN-Reichweite)
5. Firmware: `SensorSource`, Bibliothek einbinden, `WebNotifier` per WebSocket
6. `PhaseDetector`, `Log`
