# Aufnahmen (`data/`)

Aufgezeichnete Bewegungen im Zeilenformat, gebraucht von `test_dateien` und der PC-App.

| Zeile | Bedeutung |
|---|---|
| `M;<millis>;<ax>;<ay>;<az>` | Messwert, 100 Hz, Werte in g (Rohwerte, nicht kalibriert) |
| `T;<millis>` | Doppeltippen erkannt (ADXL345) |

Dateiname: `<szenario>_<nr>.txt`.

## Aufnahme 1 (15.12.2026)

**Messaufbau**
- ESP32-C3 SuperMini + ADXL345 (±16 g, 100 Hz) an einem Gürtel um einen schweren Rucksack, Sensor in Hüfthöhe (statt Puppe).
- Sturz: Rucksack aufrecht in Hüfthöhe gehalten, etwa 2 s Ruhe, dann kippen bzw. fallen lassen auf ein Kissen, danach liegen lassen.
- Alltag (`hinsetzen`, `gehen`): Gürtel selbst umgeschnallt.
- **Sensorlage:** Im Stehen zeigt die **y-Achse nach unten** (y ≈ −1 g).
- Firmware: Branch `esp/aufzeichnen` (Commit `578974e`). Doppeltippen: Schwelle 3 g, Dauer 30 ms, Totzeit 100 ms, Fenster 250 ms, per Registerabfrage alle 10 ms.
- Werkzeug: Branch `werkzeug/aufnahme` (Commit `3f35ed8`).

**Übersicht**

| Szenario | Anzahl | Was passiert |
|---|---|---|
| `sturz-vorwaerts` | 5 | Sturz nach vorne |
| `sturz-seitlich` | 5 | Sturz zur Seite |
| `sturz-liegen` | 3 | Sturz, danach etwa 20 s liegen |
| `sturz-tipp-1s` | 3 | Sturz, dann Doppeltippen (gedacht nach etwa 1 s, tatsächlich nach 1,6–2,0 s) |
| `sturz-tipp-4s` | 3 | Sturz, dann Doppeltippen nach etwa 5 s |
| `hinsetzen` | 5 | mit Gürtel auf einen Stuhl setzen |
| `gehen` | 5 | mit Gürtel gehen |
| `schuetteln` | 3 | kräftig schütteln |
| `ablegen` | 2 | Rucksack abnehmen und abstellen |
| `doppeltipp` | 5 | nur Doppeltippen, Rucksack liegt |

Noch nicht aufgenommen: `sturz-rueckwaerts`. Dazu fehlen 3 × `ablegen` und 2 × `schuetteln`, siehe Aufnahmeplan in `werkzeuge/aufnahme/README.md` auf dem Branch `werkzeug/aufnahme`.

**Prüfung (alle 39 Dateien):** durchgehend 100 Hz, jeder Abstand genau 10 ms, keine Zeitlücken, keine kaputten Zeilen.

## Auffälligkeiten (wichtig für AP8)

1. **z-Achse hat einen Versatz von etwa −0,3 g.** Liegt die z-Achse oben, misst sie +0,68 g, liegt sie unten, −1,28 g. x und y stimmen auf etwa 0,1 g. Folge: |a| ist in Ruhe nicht 1 g, sondern je nach Lage 0,7 g (z oben) bis 1,3 g (z unten), im Stehen etwa 1,15 g. Die Prüfung „Liegen ≈ 1 g“ und die Fallschwelle 0,5 g sind davon betroffen.
   Möglich: Versatz in der Firmware korrigieren (Offset-Register des ADXL345) oder in der Bibliothek abziehen. Die Dateien hier bleiben Rohwerte.
2. **Der Aufprall löst selbst ein Doppeltippen aus.** In 6 von 13 Stürzen ohne Tippen kommt 0,07–0,44 s nach der Aufprallspitze eine `T`-Zeile. Eine Sperrzeit ist also nötig.
3. **Echtes Doppeltippen kommt schon nach 1,6–2,0 s** nach dem Aufprall (`sturz-tipp-1s`). Eine Sperrzeit von 2 s ab der Aufprallspitze würde das verschlucken. Nachfedern endete in diesen Aufnahmen spätestens nach 0,9 s. Etwa 1 s Sperrzeit wäre ein Kompromiss. Das hängt davon ab, ab wann `Alarmablauf` die Sperrzeit zählt.
4. **Schütteln sieht wie Fallen + Aufprall aus.** Alle drei `schuetteln`-Aufnahmen haben |a| < 0,5 g und kurz danach > 2,5 g, dazu viele `T`-Zeilen (6–13). Unterscheiden lässt sich das nur über die Liegephase danach.
5. Ein Tippen kann über 2,5 g gehen (`doppeltipp_04`: 3,95 g). Auch hier hilft nur die Liegephase bzw. eine Lageänderung.
