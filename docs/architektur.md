# Architektur (Firmware mit Webseite + PC-Tests)

Skizze zur Orientierung, kein fester Entwurf. Namen und Details legen wir beim Programmieren fest.

**Seit 10.12.2026:** Am Stand läuft alles auf dem ESP32 (WLAN-Accesspoint, Webseite). Die Bibliothek `sturz` bleibt reines Standard-C++ und wird zusätzlich auf dem PC mit CMake/`ctest` gebaut.

## Grundidee

`loop()` (ESP) bzw. `main` (PC) ist eine Schleife: **Messwert/Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren.**
Drei austauschbare Rollen (Polymorphie), die Schleife kennt nur die Oberklassen:

| Rolle | Frage | Varianten |
|---|---|---|
| `Messquelle` | Was ist der nächste Messwert? | `SensorQuelle` (ESP, ADXL345 live), `DateiQuelle` (PC, Aufnahme aus `data/`) |
| `Erkennungsverfahren` | Ist das gerade ein Sturz? | `AufprallErkennung`, `PhasenErkennung`, später `LageErkennung` |
| `Benachrichtigung` | Wem sage ich, was passiert ist? | `WebMeldung` (ESP, WebSocket an den Browser), `KonsolenMeldung` (PC), `Protokoll` |

## Klassendiagramm

```mermaid
classDiagram
    direction LR

    class Messwert {
        <<struct>>
        +zeit_ms unsigned long
        +ax, ay, az double
        +betrag() double
    }
    class Zeile {
        <<struct>>
        +art Zeilenart
        +messwert Messwert
    }
    class Zustand {
        <<enumeration>>
        Ueberwachen
        Countdown
        Abgebrochen
        Notruf
    }
    class zeileZerlegen {
        <<freie Funktion>>
        +zeileZerlegen(text) Zeile
    }
    class erzeugeVerfahren {
        <<Fabrik>>
        +erzeugeVerfahren(name) unique_ptr~Erkennungsverfahren~
    }

    class Messquelle {
        <<abstract>>
        +naechsteZeile(Zeile&) bool
    }
    class SensorQuelle
    class DateiQuelle {
        -datei ifstream
    }
    Messquelle <|-- SensorQuelle
    Messquelle <|-- DateiQuelle

    class Erkennungsverfahren {
        <<abstract>>
        +verarbeiten(Messwert) bool
        +zuruecksetzen()
        +name() string
    }
    class AufprallErkennung {
        -schwelle_g double
    }
    class PhasenErkennung {
        -phase Phase
        -fall_g, aufprall_g double
        -fenster_ms unsigned long
    }
    class LageErkennung
    Erkennungsverfahren <|-- AufprallErkennung
    Erkennungsverfahren <|-- PhasenErkennung
    PhasenErkennung <|-- LageErkennung
    erzeugeVerfahren ..> Erkennungsverfahren : erzeugt

    class Benachrichtigung {
        <<abstract>>
        +zustandGewechselt(Zustand, zeit_ms, verfahren)
    }
    class WebMeldung
    class KonsolenMeldung
    class Protokoll {
        -liste vector~Eintrag~
        +eintraege() vector~Eintrag~
    }
    Benachrichtigung <|-- WebMeldung
    Benachrichtigung <|-- KonsolenMeldung
    Benachrichtigung <|-- Protokoll

    class Alarmablauf {
        -aktuell Zustand
        -sturzzeit_ms unsigned long
        -countdown_ms, sperrzeit_ms unsigned long
        +messwert(Messwert)
        +doppeltipp(zeit_ms)
        +zuruecksetzen()
        +zustand() Zustand
        +restzeit_ms(jetzt_ms) unsigned long
    }
    Alarmablauf *-- "1" Erkennungsverfahren : unique_ptr
    Alarmablauf *-- "1..*" Benachrichtigung : vector von unique_ptr
    Alarmablauf --> Zustand
    Alarmablauf ..> Messwert
    DateiQuelle ..> zeileZerlegen

    class main {
        <<firmware loop() / app/main.cpp>>
    }
    main *-- "1" Messquelle : unique_ptr
    main *-- "1" Alarmablauf
    main ..> erzeugeVerfahren
```

Stand 16.12.2026: abgeglichen mit den Headern aus AP1. Attribute heißen `aktuell` und `liste`, weil C++ kein Attribut mit demselben Namen wie eine Methode erlaubt. `LageErkennung` ist eine Ausbaustufe. `SensorQuelle` und `WebMeldung` brauchen Arduino-Bibliotheken und liegen deshalb in `firmware/`, alle anderen Klassen in der Bibliothek. Die Ansage (Ton) macht der Browser.

**Vorschlag `Alarmablauf`:** Den Zustandsautomaten in eine eigene Klasse der Bibliothek stecken statt direkt in `main`. Dann lassen sich Countdown und Sperrzeit mit `ctest` prüfen, und `main` bleibt kurz.

## Zustandsdiagramm (Alarmablauf)

```mermaid
stateDiagram-v2
    [*] --> Ueberwachen
    Ueberwachen --> Countdown : Erkennungsverfahren meldet Sturz
    Countdown --> Countdown : T-Zeile in den ersten ca. 2 s (ignoriert, Nachfedern)
    Countdown --> Abgebrochen : T-Zeile nach der Sperrzeit
    Countdown --> Notruf : Countdown (10 s) abgelaufen
    Abgebrochen --> Ueberwachen : protokolliert als Fehlalarm
    Notruf --> Ueberwachen : Reset am Stand (Knopf auf der Webseite)
```

- **Ueberwachen:** Messwerte gehen ans Erkennungsverfahren, `T`-Zeilen werden ignoriert.
- **Countdown:** Messwerte sind egal, nur `T`-Zeilen zählen (nach der Sperrzeit).

**Zeitbasis:** Countdown und Sperrzeit mit dem `millis`-Wert aus den Messwerten rechnen; die Bibliothek ruft selbst keine Uhr auf. Dann verhält sich eine Datei auf dem PC wie live, und Tests laufen ohne Warten.

## Wo was liegt

| Ort | Inhalt |
|---|---|
| `include/sturz/`, `src/` | Bibliothek: alle Klassen ohne Arduino-Abhängigkeit und das Zerlegen einer Zeile |
| `firmware/src/` | `SensorQuelle`, `WebMeldung`, Accesspoint, Webserver, `setup()`/`loop()` |
| `firmware/data/` | Webseite (HTML/JS), per LittleFS im Flash |
| `app/main.cpp` | PC: Datei abspielen, Objekte erzeugen, Schleife |
| `tests/` | dieselbe Bibliothek mit `DateiQuelle` und Dateien aus `data/` |

## Reihenfolge beim Bauen

1. Zeile zerlegen + Tests
2. `DateiQuelle`, `AufprallErkennung`
3. `Alarmablauf` mit `KonsolenMeldung` (PC)
4. Firmware: Accesspoint + einfache Webseite (früh, wegen WLAN-Reichweite)
5. Firmware: `SensorQuelle`, Bibliothek einbinden, `WebMeldung` per WebSocket
6. `PhasenErkennung`, `Protokoll`
