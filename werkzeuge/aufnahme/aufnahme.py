#!/usr/bin/env python3
"""Aufnahme-Werkzeug fuer die Sturzerkennung (wird nicht abgegeben).

Liest die M/T-Zeilen der Aufzeichnungs-Firmware ueber USB-Seriell und
speichert jede Aufnahme als data/<szenario>_<nr>.txt.

    python aufnahme.py                      # Port automatisch suchen
    python aufnahme.py --port COM5          # Windows
    python aufnahme.py --port /dev/ttyACM0  # Linux
    python aufnahme.py --zeigen ../../data/sturz-vorwaerts_01.txt

KI-Hinweis: Dieses Werkzeug wurde mit Claude geschrieben (Entscheidung
15.12.2026, siehe CLAUDE.md). Es gehoert nicht zur Abgabe.
"""

import argparse
import math
import re
import sys
import threading
import time
from pathlib import Path

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    serial = None

BAUD = 115200
ESPRESSIF_VID = 0x303A           # USB-Hersteller-ID des ESP32-C3
LUECKE_MS = 15                   # erwartet 10 ms, ab 15 ms zaehlt es als Luecke
STANDARD_DATEN = Path(__file__).resolve().parents[2] / "data"

ZAHL = r"[-+]?\d+(?:\.\d+)?"
M_ZEILE = re.compile(rf"^M;(\d+);({ZAHL});({ZAHL});({ZAHL})$")
T_ZEILE = re.compile(r"^T;(\d+)$")


# ---------------------------------------------------------------- Zeilen

def zeile_pruefen(text):
    """Gibt ('M', t, ax, ay, az), ('T', t) oder None (kaputt) zurueck."""
    m = M_ZEILE.match(text)
    if m:
        return ("M", int(m[1]), float(m[2]), float(m[3]), float(m[4]))
    t = T_ZEILE.match(text)
    if t:
        return ("T", int(t[1]))
    return None


def datei_lesen(pfad):
    zeilen, kaputt = [], 0
    for text in Path(pfad).read_text(encoding="utf-8").splitlines():
        text = text.strip()
        if not text:
            continue
        z = zeile_pruefen(text)
        if z:
            zeilen.append(z)
        else:
            kaputt += 1
    return zeilen, kaputt


# ---------------------------------------------------------------- Auswertung

def statistik(zeilen, verworfen):
    m = [z for z in zeilen if z[0] == "M"]
    t = [z for z in zeilen if z[0] == "T"]
    print(f"  Messzeilen: {len(m)}   Doppeltippen: {len(t)}   verworfene Zeilen: {verworfen}")
    if len(m) < 2:
        print("  Zu wenige Messwerte fuer eine Auswertung.")
        return
    dauer_s = (m[-1][1] - m[0][1]) / 1000
    rate = (len(m) - 1) / dauer_s if dauer_s > 0 else 0
    abstaende = [b[1] - a[1] for a, b in zip(m, m[1:])]
    luecken = [d for d in abstaende if d >= LUECKE_MS]
    rueckwaerts = sum(1 for d in abstaende if d <= 0)
    betraege = [math.sqrt(z[2] ** 2 + z[3] ** 2 + z[4] ** 2) for z in m]
    print(f"  Dauer: {dauer_s:.1f} s   Rate: {rate:.0f} Hz (soll 100)")
    print(f"  |a|: min {min(betraege):.2f} g   max {max(betraege):.2f} g   Start {betraege[0]:.2f} g")
    if luecken:
        print(f"  Zeitluecken >= {LUECKE_MS} ms: {len(luecken)} (groesste {max(luecken)} ms)")
    else:
        print("  Keine Zeitluecken.")
    if rueckwaerts:
        print(f"  WARNUNG: {rueckwaerts}x Zeit nicht aufsteigend (ESP neu gestartet?)")


def diagramm(zeilen, titel):
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("  (Diagramm uebersprungen: matplotlib fehlt -> pip install matplotlib)")
        return
    m = [z for z in zeilen if z[0] == "M"]
    if not m:
        return
    t0 = m[0][1]
    zeit = [(z[1] - t0) / 1000 for z in m]
    betrag = [math.sqrt(z[2] ** 2 + z[3] ** 2 + z[4] ** 2) for z in m]
    plt.figure(titel, figsize=(10, 4))
    plt.plot(zeit, betrag, linewidth=0.8, label="|a|")
    plt.axhline(0.5, color="tab:orange", linestyle="--", linewidth=0.8, label="Fallen 0,5 g")
    plt.axhline(2.5, color="tab:red", linestyle="--", linewidth=0.8, label="Aufprall 2,5 g")
    erstes = True
    for z in zeilen:
        if z[0] == "T":
            plt.axvline((z[1] - t0) / 1000, color="tab:green", linewidth=1.2,
                        label="Doppeltippen" if erstes else None)
            erstes = False
    plt.xlabel("Zeit in s")
    plt.ylabel("|a| in g")
    plt.title(titel)
    plt.grid(alpha=0.3)
    plt.legend(loc="upper right")
    plt.tight_layout()
    if plt.get_backend().lower() == "agg":
        # kein Fenster moeglich (z. B. tkinter fehlt): als Bild speichern und oeffnen
        import os, subprocess, tempfile
        bild = Path(tempfile.gettempdir()) / f"{Path(titel).stem}.png"
        plt.savefig(bild, dpi=100)
        plt.close()
        if sys.platform.startswith("win"):
            os.startfile(bild)
        else:
            subprocess.Popen(["open" if sys.platform == "darwin" else "xdg-open", str(bild)],
                             stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        print(f"  Diagramm als Bild geoeffnet: {bild}")
        return
    print("  Diagramm offen, schliessen zum Weitermachen.")
    plt.show()


# ---------------------------------------------------------------- Seriell

def port_finden():
    ports = list(list_ports.comports())
    esp = [p for p in ports if p.vid == ESPRESSIF_VID]
    if len(esp) == 1:
        return esp[0].device
    kandidaten = esp or ports
    if not kandidaten:
        sys.exit("Kein serieller Port gefunden. Ist der ESP angeschlossen?")
    if len(kandidaten) == 1:
        return kandidaten[0].device
    print("Mehrere Ports gefunden:")
    for i, p in enumerate(kandidaten, 1):
        print(f"  {i}: {p.device}  {p.description}")
    while True:
        wahl = input("Nummer: ").strip()
        if wahl.isdigit() and 1 <= int(wahl) <= len(kandidaten):
            return kandidaten[int(wahl) - 1].device


def port_oeffnen(name):
    s = serial.Serial()
    s.port = name
    s.baudrate = BAUD
    s.timeout = 0.2
    s.dtr = False                # nicht setzen, sonst startet der ESP32-C3 evtl. neu
    s.rts = False
    s.open()
    return s


class Leser(threading.Thread):
    """Liest im Hintergrund Zeilen, solange 'aufnehmen' gesetzt ist."""

    def __init__(self, port):
        super().__init__(daemon=True)
        self.port = port
        self.aufnehmen = threading.Event()
        self.ende = threading.Event()
        self.zeilen = []          # (text, geprueft)
        self.verworfen = 0
        self.anfang = True        # erste Zeile nach dem Start ist meist abgeschnitten
        self.lock = threading.Lock()

    def run(self):
        rest = b""
        while not self.ende.is_set():
            try:
                daten = self.port.read(self.port.in_waiting or 1)
            except serial.SerialException as e:
                print(f"\nFehler am Port: {e}")
                self.ende.set()
                break
            if not self.aufnehmen.is_set():
                rest = b""
                continue
            rest += daten
            if self.anfang:
                if b"\n" not in rest:
                    continue
                rest = rest.split(b"\n", 1)[1]
                self.anfang = False
            *fertig, rest = rest.split(b"\n")
            with self.lock:
                for roh in fertig:
                    text = roh.decode("utf-8", errors="replace").strip()
                    if not text:
                        continue
                    z = zeile_pruefen(text)
                    if z:
                        self.zeilen.append((text, z))
                    else:
                        self.verworfen += 1

    def starten(self):
        with self.lock:
            self.zeilen, self.verworfen = [], 0
        self.port.reset_input_buffer()
        self.anfang = True
        self.aufnehmen.set()

    def stoppen(self):
        self.aufnehmen.clear()
        time.sleep(0.05)
        with self.lock:
            zeilen, verworfen = self.zeilen, self.verworfen
        return zeilen, verworfen


# ---------------------------------------------------------------- Ablauf

def szenario_name(text):
    name = text.strip().lower().replace(" ", "-")
    name = name.replace("ä", "ae").replace("ö", "oe").replace("ü", "ue").replace("ß", "ss")
    return re.sub(r"[^a-z0-9_-]", "", name)


def naechste_datei(ordner, szenario):
    nr = 1
    while (ordner / f"{szenario}_{nr:02d}.txt").exists():
        nr += 1
    return ordner / f"{szenario}_{nr:02d}.txt"


def anzeige_waehrend(leser):
    """Zeigt waehrend der Aufnahme Laufzeit und Zeilenzahl."""
    start = time.time()
    while leser.aufnehmen.is_set():
        with leser.lock:
            n = len(leser.zeilen)
        print(f"\r  laeuft {time.time() - start:5.1f} s, {n} Zeilen ... Enter = Stopp ", end="", flush=True)
        time.sleep(0.25)


def aufnehmen(args):
    if serial is None:
        sys.exit("pyserial fehlt -> pip install pyserial")
    ordner = Path(args.daten).resolve()
    ordner.mkdir(parents=True, exist_ok=True)
    portname = args.port or port_finden()
    port = port_oeffnen(portname)
    print(f"Port {portname} offen ({BAUD} Baud). Aufnahmen gehen nach {ordner}")
    print("Andere Programme mit diesem Port (z. B. seriellen Monitor) vorher schliessen.\n")
    leser = Leser(port)
    leser.start()

    szenario = None
    try:
        while not leser.ende.is_set():
            vorschlag = f" [{szenario}]" if szenario else ""
            eingabe = input(f"Szenario{vorschlag} (q = Ende): ").strip()
            if eingabe.lower() == "q":
                break
            if eingabe:
                szenario = szenario_name(eingabe)
            if not szenario:
                print("  Bitte einen Namen eingeben, z. B. sturz-vorwaerts.")
                continue
            ziel = naechste_datei(ordner, szenario)
            input(f"  {ziel.name}: Enter = Start ")
            leser.starten()
            anzeiger = threading.Thread(target=anzeige_waehrend, args=(leser,), daemon=True)
            anzeiger.start()
            input()
            zeilen, verworfen = leser.stoppen()
            anzeiger.join()
            print()
            if not zeilen:
                print("  Keine gueltigen Zeilen empfangen. Laeuft die Aufzeichnungs-Firmware?\n")
                continue
            ziel.write_text("\n".join(text for text, _ in zeilen) + "\n", encoding="utf-8")
            print(f"  gespeichert: {ziel}")
            geprueft = [z for _, z in zeilen]
            statistik(geprueft, verworfen)
            if not args.ohne_diagramm:
                diagramm(geprueft, ziel.name)
            if input("  Behalten? [J/n] ").strip().lower() == "n":
                ziel.unlink()
                print("  geloescht.")
            print()
    except (KeyboardInterrupt, EOFError):
        print()
    finally:
        leser.ende.set()
        leser.join(timeout=1)
        port.close()
        print("Port geschlossen.")


def zeigen(pfad, ohne_diagramm):
    zeilen, kaputt = datei_lesen(pfad)
    print(Path(pfad).name)
    statistik(zeilen, kaputt)
    if not ohne_diagramm:
        diagramm(zeilen, Path(pfad).name)


def main():
    p = argparse.ArgumentParser(description="Aufnahmen der Sturzerkennung speichern und ansehen.")
    p.add_argument("--port", help="serieller Port, z. B. COM5 oder /dev/ttyACM0 (sonst automatisch)")
    p.add_argument("--daten", default=STANDARD_DATEN, help=f"Zielordner (Standard: {STANDARD_DATEN})")
    p.add_argument("--zeigen", metavar="DATEI", nargs="+", help="vorhandene Aufnahme(n) auswerten statt aufnehmen")
    p.add_argument("--ohne-diagramm", action="store_true", help="kein Diagramm anzeigen")
    args = p.parse_args()
    if args.zeigen:
        for pfad in args.zeigen:
            zeigen(pfad, args.ohne_diagramm)
    else:
        aufnehmen(args)


if __name__ == "__main__":
    main()
