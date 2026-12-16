# Plan: Aufbau des C++-Codes (vorlesungsnah)

Stand: 14.12.2026, Entscheidungen vom 15.12.2026 eingearbeitet. Grundlage: Vorlesung „Einführung in C++“ W04–W08 (Nachbereitung im Vault), `docs/architektur.md`, `docs/plan-wlan.md`.

Dieser Plan legt fest, **welche Klassen es gibt, was sie tun und welche Vorlesungsinhalte dahinterstecken**. Er enthält absichtlich keinen Code (Regel in `CLAUDE.md`): Methoden stehen nur in Worten da, die Deklarationen und Rümpfe schreiben wir selbst.

**Leitregel:** Ein Vorlesungskonzept kommt nur rein, wenn es bei uns ein echtes Problem löst. Was nur „gezeigt werden soll“, lassen wir weg (siehe Abschnitt 4).

> [!warning] Termin
> Laut Folie W04 S. 25 ist die **Abgabe (Code, Doku, Poster) am Freitag vor Woche 14**. Unsere Annahme: **Fr 08.01.2027, 12:00**. Das ist zwei Wochen vor der SemCon, und dazwischen liegen die Feiertage. **In ILIAS prüfen!** Der Zeitplan unten rechnet mit diesem Termin.

> [!note] Entscheidungen vom 15.12.2026
> - **Abgegeben werden die Bibliothek `sturz` und die Tests** (CMake/`ctest`). Die Fabrikfunktion „Verfahren aus Name“ liegt in der Bibliothek.
> - **PC-App (`app/`)** gibt es doch: mit KI geschrieben, damit wir beide ohne Hardware entwickeln können. Ob sie abgegeben wird, ist offen (eher nicht), siehe 2.6.
> - **`DateiQuelle` bleibt in der Bibliothek**, weil `test_dateien` sie braucht und sie reines Standard-C++ ist.
> - **PC-Werkzeug zum Speichern der Aufnahmen** in `werkzeuge/aufnahme/`: mit viel KI geschrieben, nicht abgegeben, nicht im CMake-Build (siehe Abschnitt 2.7).
> - Die Arbeit ist in **Arbeitspakete AP1–AP10** aufgeteilt (Abschnitt 5, Details im geteilten Dokument).

---

## 1. Überblick: Vorlesung → Projekt

| Woche | Konzept aus der Vorlesung | Wo bei uns | Stufe |
|---|---|---|---|
| W02/W03 | Funktionen, Referenzen, `const&` | Zeile zerlegen; Messwerte per `const&` übergeben; Quelle liefert über Referenz-Parameter | natürlich |
| W04 | `std::string` statt C-String, „kein einziges `delete` im eigenen Code“, `-Wall -Wextra`, AddressSanitizer | überall `std::string`; kein `new`/`delete`; Warnungen und Sanitizer im CMake-Debug-Build | natürlich |
| W05 | `struct` für reine Datenbündel, `class` für Objekte mit Regeln | `Messwert`, `Zeile` als `struct`; alle anderen als `class` | natürlich |
| W05 | Datenkapselung: Attribute `private`, Regeln im Konstruktor/Setter durchsetzen | Schwellwerte, Countdown-Dauer, Sperrzeit: nur über Konstruktor, dort geprüft | natürlich |
| W05/W06 | Konstruktor mit Initialisierungsliste, Defaultwerte | `AufprallErkennung(schwelle = 2,5 g)`, `Alarmablauf(…, countdown = 10 s, sperrzeit = 2 s)` | natürlich |
| W06 | Regel der Null | keine eigenen Kopierkonstruktoren/Destruktoren (außer virtuellem Destruktor in Basisklassen) | natürlich |
| W06 | Operatorüberladung (`friend operator<<`) | Ausgabe von `Messwert` bzw. `Zustand` in Tests und Konsole | wenn wir wollen |
| W07 | Vererbung, abstrakte Klasse, rein virtuelle Methoden | `Messquelle`, `Erkennungsverfahren`, `Benachrichtigung` | **Pflicht** |
| W07 | `virtual`-Destruktor, `override`, `final` | in jeder Basis bzw. jeder abgeleiteten Klasse; `final` an Blattklassen | natürlich |
| W08 | `std::unique_ptr`, `std::make_unique`, `std::move` | `Alarmablauf` besitzt sein Verfahren und seine Benachrichtigungen; die Firmware bzw. der Test besitzt die Quelle | **Pflicht** |
| W08 | „Besitz steht in der Signatur“, Fabrikfunktion | Konstruktor von `Alarmablauf` übernimmt per `unique_ptr`; Fabrik „Verfahren nach Name erzeugen“ in der Bibliothek | natürlich |
| W08 | `std::vector<std::unique_ptr<Basis>>` | Liste der Benachrichtigungen in `Alarmablauf` | **Pflicht** (STL) |
| W08 | RAII (`std::ifstream`), Ausnahmen `throw`/`try`/`catch` | `DateiQuelle` hält die Datei als `ifstream`; kaputte Zeile → `std::invalid_argument`, Quelle fängt und überspringt | natürlich |
| W09–W11 (Foliensätze fehlen uns noch; laut Semesterplan W01 Folie 8: Smart Pointer II, STL, Projektstruktur & Tests) | STL-Container über `vector` hinaus, CMake, `ctest` | `std::vector`, evtl. `std::deque`; CMake-Gerüst aus der Anleitung; Tests über Rückgabewert von `main` | anpassen, wenn Folien kommen |

## 2. Die Klassen

Alles in der Bibliothek `sturz` steht im Namensraum `sturz`, Header in `include/sturz/`, Quellen in `src/`. Header mit Include-Guard `#ifndef STURZ_<DATEINAME>_HPP` / `#define` / `#endif` (W01, Folie 38: der Prof bevorzugt Guards vor `#pragma once`; Aufteilung Header und Quelldatei: W02).

### 2.1 Daten (`struct`, W05)

**`Messwert`** (`messwert.hpp`)
- Zeit in ms (`millis` vom ESP) und die drei Achsen in g.
- Dazu eine kleine Rechnung „Betrag |a|“. Als `const`-Methode oder als freie Funktion, wie im W05-Beispiel `betrag(vector3d)`. Ihr entscheidet.
- Optional: `operator<<` für die Ausgabe (W06).

**`Zeile`** (`zeile.hpp`)
- Was eine Quelle liefert: entweder ein Messwert oder ein Doppeltippen mit Zeitpunkt.
- Inhalt: eine Art (Messung / Tipp) und ein `Messwert` (beim Tipp zählt nur die Zeit).
- Für die Art reicht ein `enum class`. Das kam in der VL nicht vor, ist aber die übliche Lösung und kein Umweg.

**Freie Funktion „Zeile zerlegen“** (`zeile.hpp` / `zeile.cpp`)
- Nimmt einen Text (`const std::string&`) im Zeilenformat `M;…` oder `T;…` und gibt eine `Zeile` zurück.
- Bei kaputtem Text: `throw std::invalid_argument` mit Meldung (W08, Thema „Ausnahme“). Dann sieht der Aufrufer genau, was falsch war, und muss nicht raten, ob ein Rückgabewert gültig ist.
- Erste Testfälle: gültige `M`-Zeile, gültige `T`-Zeile, zu wenige Felder, Buchstaben statt Zahl, leere Zeile.

### 2.2 Messquellen (W07, abstrakte Klasse)

**`Messquelle`** (abstrakt, `messquelle.hpp`)
- Virtueller Destruktor (`= default`).
- Rein virtuelle Methode „nächste Zeile holen“: Sie schreibt die Zeile in einen Referenz-Parameter und gibt `true` zurück, solange es Daten gibt, `false` am Ende (Datei zu Ende). Das ist mit W03 (Referenz) vorlesungsnäher als `std::optional`. `optional` wäre aber auch in Ordnung.
- **Offen (AP1):** Was heißt `false` bei `SensorQuelle`? Der Sensor endet nie. Möglich: `false` = „gerade kein neuer Wert“ (noch keine 10 ms vergangen) oder nie `false`.

**`DateiQuelle final`** (Bibliothek, bleibt dort: `test_dateien` braucht sie, reines Standard-C++)
- Konstruktor bekommt den Dateinamen und öffnet die Datei als `std::ifstream`-Attribut. Das ist RAII aus W08: Die Datei wird automatisch geschlossen, kein Destruktor nötig.
- Lässt sich die Datei nicht öffnen: Ausnahme im Konstruktor. Ein halb fertiges Objekt gibt es dann nicht.
- „Nächste Zeile“ liest Text, zerlegt ihn, fängt die Ausnahme bei kaputten Zeilen (`catch` per `const&`) und überspringt sie. Leere Zeilen und Kommentare werden ebenfalls übersprungen.

**`SensorQuelle final`** (nur `firmware/src/`, braucht Arduino)
- Liest den ADXL345. Wurde seit dem letzten Aufruf ein Doppeltippen gemeldet (Interrupt an GPIO5), liefert sie eine `T`-Zeile, sonst eine `M`-Zeile.
- Den Sensor (Objekt aus `ADXL345_WE`) bekommt sie geliehen per Referenz, sie besitzt ihn nicht (W08: „`T&` leiht nur“).
- Hier gibt es keinen Text zum Zerlegen, sie baut den `Messwert` direkt.

### 2.3 Erkennungsverfahren (W07, Pflicht-Polymorphie)

**`Erkennungsverfahren`** (abstrakt)
- Virtueller Destruktor.
- Rein virtuell:
  - „Messwert verarbeiten“ (bekommt `const Messwert&`, gibt `true` zurück, wenn gerade ein Sturz erkannt wurde)
  - „zurücksetzen“ (vergisst den inneren Zustand)
  - „Name“ (`const`, gibt einen `std::string` für Anzeige und Protokoll zurück)
- Vereinfachung gegenüber `architektur.md`: `bool` statt `optional<Sturzereignis>`. Die Zeit kennt `Alarmablauf` ohnehin aus dem Messwert. `Sturzereignis` fällt damit weg.

**`AufprallErkennung final`**
- Ein `private`-Attribut „Schwelle in g“. Der Konstruktor hat den Defaultwert 2,5, eine Initialisierungsliste (W06) und lehnt Werte ≤ 1 g mit Ausnahme ab (Datenkapselung W05).
- Sturz, sobald |a| über der Schwelle liegt. Einfach, absichtlich mit Fehlalarmen.

**`PhasenErkennung`**
- Eigener kleiner Zustandsautomat: Warten auf Fallen → Fallen gesehen (Zeit merken) → Aufprall innerhalb des Zeitfensters → Liegen bestätigt → Sturz.
- Schwellen und Zeitfenster als `private`-Attribute mit Defaultwerten im Konstruktor.
- Phase 3 (Liegen) braucht etwas Ruhe-Dauer. Dafür reicht ein Zeitstempel. Wer die letzten n Werte mitteln will, nimmt `std::deque<Messwert>` als Ringpuffer (STL-Container über `vector` hinaus). Nur, wenn es die Erkennung wirklich besser macht.
- Nicht `final`, falls `LageErkennung` davon erbt.

**Fabrikfunktion „Verfahren aus Name erzeugen“** (Bibliothek, seit 15.12.)
- Freie Funktion: bekommt einen Namen (`const std::string&`) und gibt `std::unique_ptr<Erkennungsverfahren>` zurück, erzeugt mit `std::make_unique` (W08).
- Unbekannter Name: Ausnahme.
- Wird von der Firmware und von `test_dateien` benutzt, damit beide das Verfahren gleich auswählen.

**`LageErkennung final`** (Ausbau, nur wenn Zeit bleibt)
- Erbt von `PhasenErkennung` und prüft zusätzlich den Winkel vorher/nachher. Ruft die Basis-Version auf und ergänzt sie: die einzige Stelle, an der „Basismethode erweitern“ aus W07 natürlich vorkommt.

### 2.4 Benachrichtigungen (W07)

**`Benachrichtigung`** (abstrakt)
- Virtueller Destruktor.
- Rein virtuell „Zustand gewechselt“: bekommt den neuen Zustand, die Zeit in ms und den Namen des Verfahrens.

**`Protokoll final`** (Bibliothek)
- Sammelt jeden Wechsel als Eintrag in einem `std::vector` (STL). Ein Eintrag ist ein kleines `struct`.
- `const`-Methode zum Auslesen der Einträge. Damit lässt sie sich gut testen, und am Stand lässt sich später eine Statistik daraus machen (Fehlalarme, Notrufe).

**`KonsolenMeldung final`** (`app/`, nur PC, mit KI geschrieben)
- Gibt den Wechsel mit `std::cout` aus. Gehört zur App, nicht zur Bibliothek. Die Tests nutzen `Protokoll`.

**`WebMeldung final`** (nur `firmware/src/`)
- Schickt den Wechsel als JSON über den WebSocket (das Format aus WLAN-Schritt 5).
- Den WebSocket bekommt sie geliehen per Referenz oder Zeiger und besitzt ihn nicht.
- Den Countdown schickt die Firmware-Schleife zusätzlich jede Sekunde mit. Das ist kein Zustandswechsel, deshalb gehört es nicht in diese Klasse.

### 2.5 `Alarmablauf` (Herzstück, kein Erben)

- `class` mit `private`-Attributen:
  - aktueller `Zustand` (`enum class`: Überwachen, Countdown, Abgebrochen, Notruf)
  - Sturzzeit in ms
  - Countdown-Dauer und Sperrzeit
  - **`std::unique_ptr<Erkennungsverfahren>`**
  - **`std::vector<std::unique_ptr<Benachrichtigung>>`**
- **Konstruktor** übernimmt das Verfahren als `unique_ptr` per Wert, die Aufrufer übergeben es mit `std::move`. „Besitz steht in der Signatur“ (W08). Countdown 10 s und Sperrzeit 2 s als Defaultwerte, damit Tests kürzere Zeiten setzen können.
- **„Benachrichtigung hinzufügen“** übernimmt ebenfalls einen `unique_ptr` und hängt ihn an den `vector` an.
- **„Messwert“** bekommt `const Messwert&`:
  - Im Zustand Überwachen geht der Wert ans Verfahren. Meldet es einen Sturz, wechselt der Zustand zu Countdown.
  - Im Zustand Countdown wird nur geprüft, ob die Zeit abgelaufen ist, dann geht es zu Notruf.
  - Die Zeit kommt immer aus dem Messwert, die Bibliothek fragt keine Uhr.
- **„Doppeltipp“** bekommt die Zeit in ms. Im Countdown und nach der Sperrzeit wechselt der Zustand zu Abgebrochen, sonst wird der Tipp ignoriert.
- **„Zurücksetzen“** (Reset-Knopf auf der Webseite) setzt den Zustand auf Überwachen und setzt das Verfahren zurück.
- **Getter** `const`: Zustand und Restzeit des Countdowns (bekommt die aktuelle Zeit). Getter nur dort, wo sie etwas liefern, das außen gebraucht wird (W05).
- **Private Hilfsmethode** „Zustand wechseln“: setzt den Zustand und ruft in einer Schleife über den `vector` jede Benachrichtigung auf. Das ist die Polymorphie-Stelle wie in A07 („Gesamtfläche über `Figur*`“).
- **Offen (AP1):** Geht es von Abgebrochen sofort zurück auf Überwachen oder erst beim nächsten Messwert? Das legt ihr fest und schreibt es als Test fest.
- `Alarmablauf` ist wegen der `unique_ptr` automatisch nicht kopierbar. Das ist gewollt, Regel der Null (W06).

### 2.6 Hauptprogramm (dünn)

**`app/main.cpp`** (PC, CMake, mit KI geschrieben, Entscheidung 15.12.)
- Zweck: Wir können beide ohne Hardware entwickeln. Die App spielt eine Aufnahme aus `data/` durch die Bibliothek ab und zeigt die Zustandswechsel auf der Konsole.
- Nutzt `DateiQuelle`, die Fabrik aus der Bibliothek (2.3), `Alarmablauf` mit `KonsolenMeldung` und `Protokoll`.
- Abgabe offen, eher nicht. Die Pflichtteile decken Bibliothek und Tests ab. Wird sie abgegeben, steht sie in der Offenlegung des KI-Einsatzes.

**`firmware/src/main.cpp`** (ESP)
- Accesspoint, Webserver und WebSocket kommen aus dem Versuch `esp/wlan-geruest` (Nachschlagewerk) und werden gezielt in den Branch `esp/firmware` übernommen. Auf `main` ist bis dahin der Sensortest bzw. die Aufzeichnungs-Firmware.
- Dazu `SensorQuelle`, `Alarmablauf` mit `WebMeldung` und die Schleife in `loop()`, getaktet auf 100 Hz.
- Reset-Knopf der Webseite ruft „Zurücksetzen“ auf.
- Die Bibliothek wird über eine `library.json` im Hauptordner eingebunden, in `firmware/platformio.ini` per `lib_deps = sturz=symlink://../`, Plattform fest auf `espressif32 @ 9.0.0` (am 16.12. getestet: baut, C++20). Anleitung: AP1, Schritt 8.

### 2.7 Werkzeug „Aufnahme“ (`werkzeuge/aufnahme/`, wird nicht abgegeben)

- PC-Werkzeug: liest den seriellen Port, speichert die `M`/`T`-Zeilen in `data/<szenario>_<nr>.txt`, Szenarioname, Start/Stopp, optional ein Diagramm des Betrags.
- Wird mit viel KI geschrieben (Entscheidung 15.12.). Liegt deshalb außerhalb von `src/`, `app/` und dem CMake-Build und wird nicht abgegeben.
- Liegt nur auf dem dauerhaften Branch `werkzeug/aufnahme` (Python mit eigener `.venv`, Anleitung im README dort) und wird nicht nach `main` gemergt.
- **Offen:** Prof per Mail fragen, ob das in Ordnung ist (zusammen mit der schriftlichen Bestätigung der KI-Regel vom 10.12.).

## 3. Tests (`tests/`)

Ein Test-Framework kam in der VL nicht vor. Deshalb wie in der CMake-Anleitung: **ein Testprogramm pro Bereich, `main` gibt 0 oder 1 zurück**, `ctest` wertet das aus. Eine kleine eigene Prüffunktion (Bedingung + Text, zählt Fehler) schreibt ihr einmal und nutzt sie in allen Testprogrammen.

| Testprogramm | Prüft |
|---|---|
| `test_zeile` | Zerlegen: gültige `M`/`T`-Zeilen, kaputte Zeilen werfen (Ausnahme wird im Test gefangen und als „bestanden“ gezählt) |
| `test_erkennung` | `AufprallErkennung`/`PhasenErkennung` mit **selbst gebauten Messwerten im Testcode** (Ruhe → Fallen → Aufprall → Liegen ⇒ Sturz; falsche Reihenfolge ⇒ kein Sturz; Schwelle ≤ 1 g ⇒ Ausnahme) |
| `test_alarmablauf` | Sturz ⇒ Countdown; Tipp in der Sperrzeit ⇒ bleibt Countdown; Tipp danach ⇒ Abgebrochen; Zeit um ⇒ Notruf; Zurücksetzen ⇒ Überwachen. Läuft ohne Warten, weil die Zeit aus den Messwerten kommt |
| `test_dateien` | `DateiQuelle` mit Dateien aus `data/`: Sturzaufnahmen ⇒ Sturz, Alltagsaufnahmen ⇒ kein Sturz (`PhasenErkennung`) |

Für `test_dateien` übergibt CMake den Pfad zu `data/`, damit die Tests von jedem Build-Ordner aus laufen.

CMake bekommt Warnungen (`-Wall -Wextra` bzw. `/W4`) und unter Linux im Debug-Build AddressSanitizer (W04).

## 4. Bewusst **nicht** drin (wäre erzwungen)

| Konzept | Warum nicht |
|---|---|
| eigener Kopierkonstruktor / Zuweisungsoperator, Regel der Drei | Wir haben keinen rohen Besitz. Regel der Null ist die bessere Antwort, und genau das können wir im Fachgespräch erklären |
| `new` / `delete`, rohe besitzende Zeiger | Ziel aus W04: kein `delete` im eigenen Code. Überall `make_unique` |
| `shared_ptr` | jedes Objekt hat genau einen Besitzer |
| Singleton | nichts bei uns muss global einmalig sein |
| Mehrfachvererbung, `protected`/`private`-Vererbung | kein Anwendungsfall |
| Operatoren wie `+`, `==` für `Messwert` | keine offensichtliche Bedeutung, die wir brauchen. Nur `<<` für die Ausgabe, falls nützlich |

Fürs Fachgespräch ist diese Tabelle Gold wert: Sie zeigt, dass wir die Konzepte kennen **und** wissen, wann man sie nicht braucht.

## 5. Arbeitspakete und Zeitplan (seit 15.12.)

Details, Checklisten und Wer-Zuordnung im geteilten Dokument „Arbeitspakete Bibliothek sturz“ (Claude Doc, nur über den Docs-Connector bearbeiten): https://claude.ai/artifact/BoxCE2D61cZRVkFvshDLBB

| AP | Inhalt | Wer |
|---|---|---|
| AP1 | Gerüst + Schnittstellen: CMake, `ctest`, alle Header mit Signaturen, offene Punkte klären | Beide |
| AP2 | `Messwert`, `Zeile`, Zerlegen + `test_zeile` | Svea |
| AP3 | `Messquelle`, `DateiQuelle` + `test_dateien` | Svea |
| AP4 | `Erkennungsverfahren`, `AufprallErkennung`, Fabrik + `test_erkennung` | Cedric |
| AP5 | `Zustand`, `Benachrichtigung`, `Protokoll` | Svea |
| AP6 | `Alarmablauf` (`unique_ptr`, `vector`) + `test_alarmablauf` | Svea |
| AP7 | `PhasenErkennung` | Cedric |
| AP8 | Aufnahmen auswerten (Sensitivität/Spezifität), Schwellen einstellen | Cedric |
| AP9 | Abschluss + Doku-Beiträge, bis Mi 06.01. | Beide |
| AP10 | `LageErkennung` (Ausbau nach der Abgabe) | Cedric |

**Ablauf:**

| Wann | Was |
|---|---|
| Di 15.12. | Testdaten aufnehmen: Firmware zum Aufzeichnen (Branch `esp/aufzeichnen`) und Werkzeug (Branch `werkzeug/aufnahme`) bleiben dauerhaft auf ihren Branches und werden **nicht** nach `main` gemergt. Nur die Aufnahmen kommen per PR nach `main` (Branch `daten/aufnahmen-1` von `main`) |
| ab Mi 16.12. | AP1 gemeinsam (`sturz/ap1-geruest`), danach parallel nach Arbeitspaketen (`sturz/ap2-zeile` …). **Jedes AP endet mit dem ESP-Check:** Wer den ESP hat, baut die neuen Teile in `firmware/check/main.cpp` ein, flasht und prüft im Monitor, erst dann wird gemergt (Anleitung: AP1, Schritt 8) |
| bis Mi 06.01. | AP9: Abschluss und Doku |
| **Fr 08.01., 12:00** | **Abgabe** Code (Bibliothek + Tests mit CMake), Doku, Poster A1 |
| parallel ab AP1 | Firmware wächst mit (Prüf-Sketch nach AP2, AP4, AP6, AP7), daraus `esp/firmware` mit `SensorQuelle`, `WebMeldung`, WLAN |
| bis Fr 22.01. | Firmware fertig, AP10, Stand üben, SemCon |

Mindestziel für die Abgabe: AP1–AP6 und AP9. Damit sind alle Pflichtteile drin. AP7/AP8 machen die Erkennung gut, die Firmware ist für die Demo wichtig, für die Pflichtteile nicht.

## 6. Abweichungen zu `docs/architektur.md`

Wenn ihr den Plan so übernehmt, passe ich `architektur.md` an:

- `Erkennungsverfahren` gibt `bool` statt `Sturzereignis?` zurück. `Sturzereignis` entfällt.
- `Messquelle` liefert die Zeile über einen Referenz-Parameter und `bool` statt nur einer Zeile.
- `Benachrichtigung` meldet einen **Zustandswechsel** (nicht nur einen Sturz), damit auch Abgebrochen und Notruf ankommen.
- `Alarmablauf` bekommt „Zurücksetzen“ und die Getter für Zustand und Restzeit.

## 7. Fragen an den Prof (Ergänzung zu `plan-wlan.md`)

1. Ist der Abgabetermin wirklich Fr 08.01.2027, 12:00?
2. Sind Tests ohne Framework (eigene Prüffunktion, `ctest` über den Rückgabewert) in Ordnung?
3. Reichen Bibliothek + Tests im CMake-Build, während die Live-Demo auf dem ESP läuft? Oder muss eine App mit abgegeben werden (unsere PC-App ist mit KI geschrieben)?
4. Ist es in Ordnung, dass wir das nicht abgegebene PC-Werkzeug `werkzeuge/aufnahme/` mit viel KI schreiben? (Mail zusammen mit der schriftlichen Bestätigung der KI-Regel vom 10.12.)
