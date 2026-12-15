# Werkzeug „Aufnahme“

Speichert die Messdaten der Aufzeichnungs-Firmware (USB-Seriell) als Dateien in `data/`.

> **KI-Hinweis:** Dieses Werkzeug wurde mit Claude geschrieben (Entscheidung 15.12.2026, siehe `CLAUDE.md`). Es wird **nicht abgegeben** und ist nicht Teil des CMake-Builds.

## Einrichten (einmal pro Rechner)

Python 3 wird gebraucht. Unter Windows bei der Installation „Add Python to PATH“ anhaken.

Die Pakete kommen in eine eigene Umgebung (`.venv`) im Werkzeug-Ordner, nicht ins System-Python. Die Umgebung liegt nicht im Git (`.gitignore`), jeder legt sie selbst an. Aus dem Hauptordner des Repos:

**Linux:**

```bash
python3 -m venv werkzeuge/aufnahme/.venv
werkzeuge/aufnahme/.venv/bin/pip install -r werkzeuge/aufnahme/requirements.txt
```

**Windows (PowerShell):**

```powershell
py -m venv werkzeuge\aufnahme\.venv
werkzeuge\aufnahme\.venv\Scripts\pip install -r werkzeuge\aufnahme\requirements.txt
```

`matplotlib` ist nur für das Diagramm nötig. Ohne wird das Diagramm übersprungen.

**Starten** immer mit dem Python aus der Umgebung:

| System | Befehl |
|---|---|
| Linux | `werkzeuge/aufnahme/.venv/bin/python werkzeuge/aufnahme/aufnahme.py` |
| Windows | `werkzeuge\aufnahme\.venv\Scripts\python werkzeuge\aufnahme\aufnahme.py` |

Alternativ die Umgebung einmal pro Terminal aktivieren (`source werkzeuge/aufnahme/.venv/bin/activate` bzw. `werkzeuge\aufnahme\.venv\Scripts\Activate.ps1`), dann reicht `python werkzeuge/aufnahme/aufnahme.py`. In VS Code: „Python: Select Interpreter“ → `.venv` aus `werkzeuge/aufnahme`.

## Aufnehmen

1. ESP mit der Aufzeichnungs-Firmware anstecken. Seriellen Monitor in VS Code/PlatformIO **schließen** (nur ein Programm darf den Port offen haben).
2. Aus dem Hauptordner des Repos starten:

   ```bash
   werkzeuge/aufnahme/.venv/bin/python werkzeuge/aufnahme/aufnahme.py
   ```

   (Windows: siehe Tabelle oben.)

   Der Port wird automatisch gesucht (ESP32-C3 an der USB-Hersteller-ID). Sonst angeben: `--port COM5` (Windows) bzw. `--port /dev/ttyACM0` (Linux).
3. Ablauf je Aufnahme:
   - Szenario eingeben, z. B. `sturz-vorwaerts`. Leer lassen = gleiches Szenario wie zuvor.
   - Enter = Start, Bewegung machen, Enter = Stopp.
   - Gespeichert wird als `data/<szenario>_<nr>.txt`, die Nummer zählt automatisch hoch (`_01`, `_02`, …).
   - Danach kommen eine Kurzstatistik und ein Diagramm von |a| (Schwellen 0,5 g und 2,5 g gestrichelt, Doppeltippen grün).
   - „Behalten? [J/n]“: `n` löscht die Aufnahme wieder (z. B. Kabel verheddert).
   - `q` beendet.

Gespeichert werden nur gültige Zeilen (`M;<millis>;<ax>;<ay>;<az>` und `T;<millis>`). Alles andere wird gezählt und als „verworfene Zeilen“ gemeldet.

## Vorhandene Aufnahmen ansehen

```bash
werkzeuge/aufnahme/.venv/bin/python werkzeuge/aufnahme/aufnahme.py --zeigen data/sturz-vorwaerts_01.txt
```

Mehrere Dateien gehen auch (`data/sturz-*.txt`). Mit `--ohne-diagramm` nur die Statistik.

## Was die Statistik prüft

| Angabe | Erwartung |
|---|---|
| Rate | etwa 100 Hz |
| \|a\| in Ruhe (Start) | etwa 1 g |
| Zeitlücken | keine Abstände ≥ 15 ms (erwartet 10 ms) |
| Zeit nicht aufsteigend | darf nicht vorkommen (sonst ist der ESP mitten in der Aufnahme neu gestartet) |
| verworfene Zeilen | 0 (sonst gibt die Firmware noch Debug-Text aus) |

## Szenarien (Aufnahmeplan 15.12.)

Sturz vorwärts / seitlich / rückwärts je ~5×, Sturz + Liegenbleiben, Sturz + Doppeltippen nach ~1 s und ~4 s, Hinsetzen / Gehen / Schütteln / Ablegen je ~5×, nur Doppeltippen. Weiche Matte, langes USB-Kabel.

Namensvorschlag: `sturz-vorwaerts`, `sturz-seitlich`, `sturz-rueckwaerts`, `sturz-liegen`, `sturz-tipp-1s`, `sturz-tipp-4s`, `hinsetzen`, `gehen`, `schuetteln`, `ablegen`, `doppeltipp`.
