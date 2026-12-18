# Plan: ESP32 als WLAN-Accesspoint mit Webseite

Stand: 10.12.2026. Anlass: Input vom Prof. Dieser Plan ist für Einsteiger geschrieben. Fachbegriffe stehen ganz unten im [Glossar](#glossar).

> **Kurz gesagt:** Die Puppe braucht kein Kabel zum PC mehr. Der ESP32 in der Puppe macht sein eigenes WLAN auf. Besucher verbinden ihr Handy damit und sehen auf einer Webseite, ob ein Sturz erkannt wurde, den Countdown und den Notruf.

---

## 1. Was ändert sich gegenüber dem alten Plan?

| | Alter Plan | Neuer Plan |
|---|---|---|
| Wo läuft die Sturzerkennung? | auf dem PC | **auf dem ESP32** |
| Verbindung Puppe ↔ Anzeige | USB-Kabel | **WLAN** (eigenes Netz des ESP32) |
| Anzeige und Ton | PC-Programm | **Webseite** im Browser (Handy, Tablet, Laptop) |
| Stromversorgung am Stand | USB vom PC | USB-Netzteil oder **Powerbank** (beim Prof klären) |
| Rolle des PC | Hauptprogramm | nur noch **Entwickeln und Testen** |

Gleich bleiben: Hardware und Verdrahtung, die Klassenidee (Erkennung, AlarmSequence, Benachrichtigungen) und das Zeilenformat für aufgezeichnete Daten.

## 2. Wie es am Stand aussieht

```
        Puppe                                         Besucher
┌──────────────────────────┐                  ┌──────────────────────┐
│ ADXL345 (Sensor)         │                  │ Handy / Tablet       │
│    │ Kabel (I²C)         │      WLAN        │                      │
│ ESP32-C3                 │ ───────────────► │ Browser zeigt:       │
│  - misst 100× pro Sek.   │  „Sturzerkennung“│  „Alles ok“          │
│  - erkennt Sturz         │  192.168.4.1     │  „Sturz! 10…9…8…“    │
│  - zählt Countdown       │ ◄─────────────── │  „Notruf ausgelöst“  │
│  - liefert Webseite aus  │  Reset-Knopf     │  + Sprachansage      │
└──────────────────────────┘                  └──────────────────────┘
   Strom: Powerbank oder USB-Netzteil
```

1. Der Besucher verbindet sein Handy mit dem WLAN „Sturzerkennung“.
2. Er öffnet `192.168.4.1` im Browser (oder die Seite geht von selbst auf, siehe „Captive Portal“).
3. Er tippt auf „Start“. Ohne diese Berührung spielt der Browser keinen Ton ab.
4. Die Puppe fällt, und auf dem Handy erscheinen Countdown und Ansage.
5. Wird zweimal auf die Puppe getippt, wird abgebrochen. Sonst kommt nach 10 s „Notruf ausgelöst“.

## 3. Die Bausteine: wer macht was?

### Was **wir selbst schreiben**

| Baustein | Sprache | Was er tut |
|---|---|---|
| **Bibliothek `fall`** | C++ (Standard) | das Herz: Sturz erkennen, Zustände (Überwachen → Countdown → Abgebrochen/Notruf), Countdown und Sperrzeit |
| **Tests** | C++ (Standard) | prüfen die Bibliothek auf dem PC mit aufgezeichneten Dateien aus `data/` |
| **Firmware** | C++ (Arduino) | verbindet alles auf dem ESP32: Sensor lesen → Bibliothek → Webseite |
| **Webseite** | HTML, CSS, JavaScript | Anzeige, Countdown, Ton, Knöpfe |
| *evtl.* **PC-App** | C++ (Standard) | spielt eine aufgezeichnete Datei ab und zeigt, was die Erkennung daraus macht (nur falls der Prof eine App im CMake verlangt) |
| **Konfiguration** | CMake, `platformio.ini` | sagt den Werkzeugen, was wie gebaut wird |

### Was **fertige Bibliotheken** erledigen (wir rufen sie nur auf)

| Aufgabe | Bibliothek | Woher |
|---|---|---|
| Mit dem Sensor reden (I²C) | `Wire` | im ESP32-Arduino-Paket enthalten |
| Sensor einstellen und auslesen, Doppeltippen im Sensor | `wollewald/ADXL345_WE` | steht schon in `platformio.ini` |
| Eigenes WLAN aufmachen | `WiFi` | enthalten |
| Webseite ausliefern, WebSocket | `ESP32Async/ESPAsyncWebServer` (+ `ESP32Async/AsyncTCP`) | neu in `lib_deps` eintragen |
| Dateien (Webseite) im Flash speichern | `LittleFS` | enthalten |
| *optional:* Seite öffnet sich beim Verbinden von selbst | `DNSServer` | enthalten |
| Im Browser: Verbindung, Sprachausgabe | `WebSocket`, `speechSynthesis` | im Browser eingebaut |

**Faustregel:** Alles, was **entscheidet** (Ist das ein Sturz? Welcher Zustand? Was wird angezeigt?), schreiben wir selbst. Alles, was nur **transportiert** (Bytes über I²C, WLAN, HTTP), kommt aus Bibliotheken.

### Wie viel davon ist C++?

| Eigener Code | Sprache | Zeilen (grob geschätzt) |
|---|---|---|
| Bibliothek `fall` | C++ | 400–700 |
| Tests | C++ | 200–400 |
| Firmware | C++ | 150–250 |
| *evtl.* PC-App | C++ | 50–100 |
| Webseite | HTML/CSS/JS | 150–300 |
| Konfiguration | CMake, ini | 40–70 |

Rund **80 % unseres eigenen Codes ist C++**. Den größten Teil machen Bibliothek und Tests aus, und dort stecken auch die Pflichtteile (Klassenhierarchie mit Polymorphie, Smart Pointer, STL-Container, `ctest`, CMake).

### Einrichten oder programmieren?

| Baustein | Art | Aufwand (grob) |
|---|---|---|
| LittleFS | fast nur einrichten | ½ h |
| WLAN-Accesspoint | einrichten | ½ h |
| Webserver (Dateien ausliefern) | einrichten, nach Beispiel | ½–1 h |
| WebSocket auf dem ESP | etwas programmieren | 2–4 h |
| `WebNotifier` (Zustand → Nachricht) | programmieren, klein | 1–2 h |
| Webseite | programmieren (JavaScript) | 1–2 Tage |

Gegenüber dem alten Plan kommen etwa **2–3 Tage** dazu. Dafür fällt das Fummeln mit der seriellen Schnittstelle unter Windows und Linux weg.

## 4. Die Bibliothek läuft an zwei Orten

Das ist der Trick, damit wir trotz ESP32 die Pflichtteile (CMake, `ctest`) erfüllen:

```
                 Bibliothek „fall“ (reines Standard-C++)
                 Erkennung, AlarmSequence, Zeile zerlegen
                     │                          │
        gebaut mit PlatformIO           gebaut mit CMake
                     │                          │
           ┌─────────▼─────────┐      ┌─────────▼──────────┐
           │ ESP32 (am Stand)  │      │ PC (beim Entwickeln)│
           │ + SensorSource    │      │ + FileSource       │
           │ + WebNotifier     │      │ + Tests (ctest)     │
           └───────────────────┘      └────────────────────┘
```

Damit das klappt, gelten drei Regeln für die Bibliothek:

1. **Kein Arduino darin:** kein `#include <Arduino.h>`, kein `millis()`, `Serial` oder `Wire`. Die Zeit wird von außen übergeben.
2. **Klassen, die Arduino brauchen**, liegen in `firmware/src/`: `SensorSource` (liest den ADXL345) und `WebNotifier` (schickt an den Browser). Sie erben von unseren abstrakten Klassen `Source` bzw. `Notifier`.
3. **Die Bibliothek ist C++17.** Auf dem PC stellt CMake das ein (`CMAKE_CXX_STANDARD 17`). Die Firmware baut mit der Plattform `espressif32` 9.0.0 (Arduino-Core 4.0) ohnehin mit C++20 (`-std=gnu++2a`, geprüft am 10.12.2026 mit `pio run -v`). C++17-Code läuft dort also, `platformio.ini` braucht keine Einstellung. Umgekehrt baut C++20-Code, der nur auf dem ESP getestet wurde, auf dem PC nicht. Die PC-Tests fallen dann auf.

**Noch offen:** Wie PlatformIO die Bibliothek findet. Eine Möglichkeit ist `lib_deps = symlink://<pfad>`. Am saubersten wäre ein eigener Ordner für die Bibliothek, den CMake und PlatformIO beide einbinden. Das entscheiden wir, bevor die ersten Dateien angelegt werden.

Klassen- und Zustandsdiagramm: [architektur.md](architektur.md)

## 5. Was passiert in der Firmware? (in Worten)

**Einmal beim Start (`setup()`):**
1. Sensor einrichten: ±16 g, 100 Hz, Doppeltippen im Sensor einschalten (kein Interrupt-Pin, siehe unten)
2. Dateisystem (LittleFS) starten
3. WLAN „Sturzerkennung“ aufmachen
4. Webserver und WebSocket starten
5. Unsere Objekte erzeugen: Detector, AlarmSequence, Benachrichtigungen

**Immer wieder (`loop()`):**
1. Sind 10 ms vorbei? (mit `millis()` vergleichen, **kein** `delay`) → Interrupt-Register des Sensors über I²C lesen: Doppeltippen gemeldet? → an die AlarmSequence geben. Dann Messwert lesen, an die AlarmSequence geben
2. Hat jemand auf der Webseite „Reset“ gedrückt? → AlarmSequence zurücksetzen
3. Hat sich der Zustand geändert (oder läuft der Countdown)? → `WebNotifier` schickt es an alle Browser
4. *Optional:* Messwert als Textzeile über USB ausgeben, zum Aufzeichnen

**Doppeltippen ohne Interrupt-Pin (seit 15.12.2026):** INT1 kam am Steckbrett nicht an GPIO5 an, darum hängt der Sensor nur am I²C-Bus. Er merkt sich ein erkanntes Doppeltippen im Register `INT_SOURCE` (Bit 5), bis es gelesen wird; Lesen löscht die Meldung. Es geht also nichts verloren, es kommt höchstens 10 ms später an. Damit das Ereignis im Sensor eingeschaltet ist, braucht es trotzdem `setInterrupt(ADXL345_DOUBLE_TAP, …)`.

**Stolperfalle:**
- Der Webserver ruft seine Funktionen in einem **anderen Task** auf als `loop()`. Kommt „Reset“ von der Webseite, auch dort nur ein Flag setzen und in `loop()` reagieren.

### Nachrichten über den WebSocket (abgestimmt 10.12.2026)

Adresse: `ws://` + Adresse der Seite + `/ws` (also `ws://192.168.4.1/ws`). Die Seite trägt die IP nicht fest ein, sondern nimmt `location.host`.

**ESP → Browser** (JSON, eine Nachricht pro Zustandswechsel, an alle Browser):

| Nachricht | Bedeutung | Anzeige auf der Seite |
|---|---|---|
| `{"state":"monitoring"}` | alles normal | „Alles in Ordnung“ |
| `{"state":"countdown","remaining_ms":7300}` | Sturz erkannt, noch `remaining_ms` Millisekunden bis zum Notruf | „Sturz erkannt! 8“, zählt **selbst** herunter |
| `{"state":"emergency_call"}` | Zeit abgelaufen, Notruf (simuliert) | „Notruf ausgelöst!“ |
| `{"state":"cancelled"}` | Doppeltippen: „Mir geht's gut“ | „Abgebrochen: Mir geht es gut“ |

- Der ESP sendet nur bei einem Wechsel, nicht jede Sekunde. Beim Countdown schickt er einmal die Restzeit, die Seite zählt damit lokal (hängt eine Nachricht kurz, stimmt die Anzeige trotzdem).
- Verbindet sich ein neuer Browser, schickt der ESP den aktuellen Stand sofort (beim Countdown mit der dann noch übrigen Restzeit).

**Browser → ESP** (reiner Text):

| Nachricht | Wirkung |
|---|---|
| `reset` | zurück auf „monitoring“ (Knopf „Reset“) |

Neue Zustände oder Felder nur gemeinsam ändern: ESP (`sendState()` in `firmware/src/main.cpp`, später `WebNotifier`) und Seite (`show()` in `firmware/data/index.html`) müssen zusammenpassen.

## 6. Reihenfolge (mit Prüfpunkten)

| # | Schritt | Fertig, wenn … |
|---|---|---|
| 1 | Sensor auslesen (läuft schon teilweise: I²C-Test) | Werte in g im seriellen Monitor, ±16 g eingestellt |
| 2 | **WLAN + Testseite aus LittleFS** | Handy verbindet sich, `192.168.4.1` zeigt „Hallo“. **Reichweite im Raum testen!** |
| 3 | WebSocket-Test | ESP schickt jede Sekunde eine Zahl, die Seite zeigt sie an |
| 4 | PC: CMake-Gerüst, Zeile zerlegen + erster Test | `ctest` läuft grün |
| 5 | PC: `FileSource`, `ImpactDetector`, `AlarmSequence` + Tests | Tests mit Dateien aus `data/` grün |
| 6 | Daten aufzeichnen | ein paar Dateien in `data/`: Sturz, Hinsetzen, Hüpfen … |
| 7 | Bibliothek in die Firmware einbinden | Firmware baut mit der Bibliothek |
| 8 | `SensorSource`, `WebNotifier` | Puppe fällt → Webseite zeigt Countdown |
| 9 | Doppeltippen per I²C-Abfrage | Antippen bricht den Countdown ab |
| 10 | Webseite fertig: Ton/Sprache, Start-/Reset-Knopf, Optik | Ablauf am Handy komplett |
| 11 | `PhaseDetector`, `Log` | weniger Fehlalarme, Ereignisse werden mitgeschrieben |
| 12 | Probelauf mit Powerbank und mehreren Handys | läuft 3,5 h am Stück |

Die Schritte 2–3 (ESP) und 4–5 (PC) können parallel laufen, also eine Person pro Strang.

## 7. Risiken

| Risiko | Was wir tun |
|---|---|
| WLAN-Antenne des SuperMini schwach (bei manchen Chargen bekannt) | **Bei unserem Board bestätigt (10.12.2026):** Bei voller Sendeleistung war das WLAN am Laptop daneben nicht sichtbar, mit `WiFi.setTxPower(WIFI_POWER_8_5dBm)` sofort (Signal 82 %). Reichweite mit 8,5 dBm: bis ca. 4 m um −40 dBm, ab 4 m um −70 dBm (knapp). Mit 11 dBm über 4 m schlechter, also bleibt 8,5 dBm. Am Stand Tablet nah an die Puppe. |
| Foyer voller Handys, 2,4-GHz-Band überfüllt | vorher vor Ort testen; Handy/Tablet nah an die Puppe |
| Accesspoint lässt nur 4 Geräte gleichzeitig zu | bei `softAP` auf bis zu 10 erhöhen; ein festes Tablet als Hauptanzeige |
| Kein Ton ohne Berührung | „Start“-Knopf auf der Webseite |
| Kein Internet im ESP-WLAN | alles lokal im Flash, keine Links zu Schriften oder Bibliotheken aus dem Netz |
| Firmware und Webseite werden getrennt hochgeladen | nach Änderungen an `firmware/data/` immer auch „Upload Filesystem Image“ |

## 8. Fragen an den Prof

1. Reicht es, wenn die Bibliothek per CMake/`ctest` auf dem PC getestet wird, aber am Stand auf dem ESP32 läuft?
2. Zählt die Firmware als „App“, oder braucht es eine App im CMake-Build?
3. Ist HTML/JavaScript für die Webseite in Ordnung?
4. Ist eine Powerbank als zusätzliche Hardware erlaubt?

## 9. Neue Dateien und Ordner

| Ort | Inhalt |
|---|---|
| `firmware/data/` | Webseite: `index.html` (evtl. plus `.css`, `.js`, Audiodatei) |
| `firmware/src/` | `setup()`/`loop()`, `SensorSource`, `WebNotifier` |
| `firmware/platformio.ini` | zusätzlich: `board_build.filesystem = littlefs`, Webserver-Bibliotheken (erledigt), später die Bibliothek `fall` |
| Bibliothek, Tests, CMake | wie bisher (`include/fall/`, `src/`, `tests/`), evtl. später in einen eigenen Ordner verschoben |

## Glossar

| Begriff | Bedeutung |
|---|---|
| **Accesspoint (SoftAP)** | Der ESP32 spielt WLAN-Router: Er macht ein eigenes Netz auf, mit dem sich Handys verbinden. Ohne Internet. |
| **Webserver** | Programm auf dem ESP32, das dem Browser die Webseite schickt, wenn er `192.168.4.1` aufruft |
| **WebSocket** | dauerhaft offene Leitung zwischen Browser und ESP32. Beide können jederzeit Nachrichten schicken, ohne dass die Seite neu lädt. So kommt der Countdown live aufs Handy. |
| **LittleFS** | kleines Dateisystem im Flash-Speicher des ESP32. Dort liegt die Webseite als Datei. |
| **Flash** | der dauerhafte Speicher des ESP32 (bleibt ohne Strom erhalten) |
| **Captive Portal** | Trick, bei dem sich nach dem Verbinden mit dem WLAN die Seite von selbst öffnet (wie im Hotel-WLAN) |
| **Interrupt / Abfrage (Polling)** | Eigentlich „klingelt“ der Sensor über ein Kabel (INT1), wenn er ein Doppeltippen erkannt hat. Das hat bei uns nicht geklappt, darum fragt der ESP alle 10 ms über I²C nach (Polling) |
| **Task** | Auf dem ESP32 laufen mehrere Programmteile scheinbar gleichzeitig, z. B. `loop()` und der Webserver |
| **Bibliothek (allgemein)** | fertiger Code, den man einbindet und aufruft |
| **Bibliothek `fall`** | *unsere* eigene Bibliothek mit der Sturzerkennung |
| **PlatformIO** | Werkzeug in VS Code, das die Firmware baut und auf den ESP32 lädt |
| **CMake / ctest** | Werkzeuge, die auf dem PC unser C++ bauen bzw. die Tests ausführen |
| **`lib_deps`** | Liste in `platformio.ini`, welche Bibliotheken PlatformIO herunterladen soll |
| **Standard-C++** | C++, das auf jedem Rechner läuft (PC wie ESP32), ohne Arduino-Zusätze |
