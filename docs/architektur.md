# Architektur des PC-Programms

Skizze zur Orientierung, kein fester Entwurf. Namen und Details legen wir beim Programmieren fest.

## Grundidee

`main` ist eine Schleife: **Zeile holen → zerlegen → je nach Zustand reagieren → bei Zustandswechsel alle Benachrichtigungen informieren.**
Drei austauschbare Rollen (Polymorphie), `main` kennt nur die Oberklassen:

| Rolle | Frage | Varianten |
|---|---|---|
| `Messquelle` | Was ist die nächste Zeile? | `SerialSensor` (live), `DateiQuelle` (Aufnahme aus `data/`) |
| `Erkennungsverfahren` | Ist das gerade ein Sturz? | `AufprallErkennung`, `PhasenErkennung`, später `LageErkennung` |
| `Benachrichtigung` | Wem sage ich, was passiert ist? | `BildschirmMeldung`, `Protokoll`, später `Ansage` |

## Klassendiagramm

```mermaid
classDiagram
    direction LR

    class Messwert {
        <<struct>>
        zeit_ms
        ax, ay, az
    }
    class Sturzereignis {
        <<struct>>
        zeit_ms
        verfahren
    }
    class Zustand {
        <<enumeration>>
        Ueberwachen
        Countdown
        Abgebrochen
        Notruf
    }

    class Messquelle {
        <<abstract>>
        +lesen() Zeile
    }
    class SerialSensor
    class DateiQuelle
    Messquelle <|-- SerialSensor
    Messquelle <|-- DateiQuelle

    class Erkennungsverfahren {
        <<abstract>>
        +verarbeiten(Messwert) Sturzereignis?
        +zuruecksetzen()
        +name() string
    }
    class AufprallErkennung
    class PhasenErkennung
    class LageErkennung
    Erkennungsverfahren <|-- AufprallErkennung
    Erkennungsverfahren <|-- PhasenErkennung
    PhasenErkennung <|-- LageErkennung

    class Benachrichtigung {
        <<abstract>>
        +melden(Ereignis)
    }
    class BildschirmMeldung
    class Protokoll
    class Ansage
    Benachrichtigung <|-- BildschirmMeldung
    Benachrichtigung <|-- Protokoll
    Benachrichtigung <|-- Ansage

    class Alarmablauf {
        -zustand Zustand
        -sturzzeit_ms
        +messwert(Messwert)
        +doppeltipp(zeit_ms)
    }
    Alarmablauf *-- "1" Erkennungsverfahren : unique_ptr
    Alarmablauf *-- "1..*" Benachrichtigung : vector von unique_ptr
    Alarmablauf --> Zustand
    Alarmablauf ..> Messwert
    Erkennungsverfahren ..> Sturzereignis

    class main {
        <<app/main.cpp>>
    }
    main *-- "1" Messquelle : unique_ptr
    main *-- "1" Alarmablauf
```

`LageErkennung` und `Ansage` sind Ausbaustufen.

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
    Notruf --> Ueberwachen : Reset am Stand
```

- **Ueberwachen:** Messwerte gehen ans Erkennungsverfahren, `T`-Zeilen werden ignoriert.
- **Countdown:** Messwerte sind egal, nur `T`-Zeilen zählen (nach der Sperrzeit).

**Zeitbasis:** Countdown und Sperrzeit mit dem `millis`-Wert aus den Zeilen rechnen, nicht mit der PC-Uhr. Dann verhält sich eine Datei wie live, und Tests laufen ohne Warten.

## Wo was liegt

| Ort | Inhalt |
|---|---|
| `include/sturz/`, `src/` | alle Klassen oben und das Zerlegen einer Zeile |
| `app/main.cpp` | Quelle wählen (Kommandozeile), Objekte erzeugen, Schleife |
| `tests/` | dieselbe Bibliothek mit `DateiQuelle` und Dateien aus `data/` |

## Reihenfolge beim Bauen

1. Zeile zerlegen + Tests
2. `DateiQuelle`, `AufprallErkennung`
3. `Alarmablauf` mit `BildschirmMeldung`
4. `PhasenErkennung`, `Protokoll`
5. `SerialSensor` (Windows und Linux unterschiedlich, der fummeligste Teil)
