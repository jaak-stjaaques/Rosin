#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""ROSIN's sound check: the firmware on the computer (the host build), driven through the FM-1's panel.

  python3 tests/sound_check.py

  STILL     at power-on the crank stands: keys only knock, no tone, until SEL turns the crank
  CRANK     SEL: the strings sound; SEL again: the wheel coasts (still sounding a moment), then silence
  PITCH     every key, the melody a plain sine (FM, DEPTH 0), one chanterelle, the drones lifted, the scale and PURE
            off: the pitch against the key, in cents
  OPEN      no key, LET GO OPEN: the melody string sounds open, G4 on a vielle in G/C
  BUZZ      every BUZZ style heard with the dog loose, under the ceiling; PERCUSSIVE shorter than MEDIUM
  DOG       TIRANT loose: the dog buzzes all the time (much more top than with TIRANT tight); with strokes (TWO), the
            buzz comes and goes with them; holding SEL (the wrist pushes) makes it buzz with the TIRANT tight
  LFO       the LFO on STROKE wakes the dog with STROKE at 0
  TUNING    EDIT TUNING retunes a drone string: the gros bourdon from G2 up an octave
  SOUNDS    every factory sound, the crank turning: a phrase of notes. LEVEL (RMS while it plays), PEAK, DC
  WORST     everything up: all strings, the dog loose and hard, the space, the echo, the LFO; a fast arp
  LATCH     hold ARP: the arpeggio goes on once the keys are let go
  TRANSPOSE a key pressed on the GLO page moves the KEY, and the SEQ with it
A scenario FAILS when PEAK > 17500 (the soft ceiling sits at 16000), the DC > 300, a pitch is off by more than 4 cents,
a sound is silent, or something above does not happen. The WAVs: build/host/check/."""
import array
import math
import subprocess
import sys
import wave
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build/host/check"
BIN = OUT / "dinghy"
FS = 44100

OCT_DN, OCT_UP, FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC = range(14)
E_SEL, E_ALG, K1, K2, K3, K4, E_PRE = range(7)
FACTORY = ["FIRST TURN", "BOURBON ROAD", "THE DOG BARKS", "SOL E RE", "STEPPE SONG", "PILGRIM STONE", "WOOL AND GUT",
           "ELECTRIC HAND"]
fails = []


def build():
    OUT.mkdir(parents=True, exist_ok=True)
    subprocess.run(["cc", "-O2", "-Wall", "-Wno-unused-function", "-DDINGHY_HOST", '-DAPP_VER="check"',
                    "-Ifirmware/hal", "-Ifirmware/src", "-Ifirmware/gen", "-o", str(BIN), "firmware/src/dinghy.c"],
                   cwd=ROOT, check=True)


def run(name, lines, end):
    script = OUT / f"{name}.txt"
    script.write_text("\n".join(lines + [f"{end} end"]) + "\n")
    subprocess.run([str(BIN), str(OUT / name), str(script)], cwd=ROOT, check=True, capture_output=True, text=True)
    with wave.open(str(OUT / f"{name}.wav")) as w:
        a = array.array("h", w.readframes(w.getnframes()))
    return a[0::2]


def rms(x):
    return math.sqrt(sum(v * v for v in x) / len(x)) if x else 0.0


def seg(a, t0, t1):
    return a[int(t0 * FS):int(t1 * FS)]


def hf(x):
    """the RMS of the first difference: how much top there is"""
    d = [x[i] - x[i - 1] for i in range(1, len(x))]
    return rms(d)


def freq(x):
    """The frequency of a clean tone: upward zero crossings, interpolated."""
    c = []
    for i in range(1, len(x)):
        if x[i - 1] < 0 <= x[i]:
            c.append(i - 1 + (-x[i - 1]) / (x[i] - x[i - 1]))
    return (len(c) - 1) * FS / (c[-1] - c[0]) if len(c) > 2 else 0.0


def cents(f, midi):
    return 1200 * math.log2(f / (440 * 2 ** ((midi - 69) / 12))) if f > 0 else 9999.0


def check(ok, what):
    print(("  ok    " if ok else "  FAIL  ") + what)
    if not ok:
        fails.append(what)


# the plain melody: FM, DEPTH 0, one chanterelle; COTTON bare; every drone lifted; no knock, LET GO STOP; the scale and
# PURE off; no strokes. FIRST TURN: a vielle in G/C (the key C)
SETUP = ["100 btn 6", f"150 enc {E_ALG} 4", f"200 enc {K2} -50", f"250 enc {K4} -10",
         "300 btn 6", f"350 enc {K4} -50",
         "400 btn 6", "450 btn 6", f"500 enc {K1} -50", f"520 enc {K2} -50", f"540 enc {K3} -50", f"560 enc {K4} -50",
         "600 btn 4", f"650 enc {K3} -50",
         "700 btn 7", f"720 enc {K3} -1", f"740 enc {K4} -1", "760 btn 8", f"780 enc {K3} -20"]
PLAIN = SETUP + ["620 btn 4", f"670 enc {K4} 5", "800 btn 3"]


def still():
    print("STILL")
    a = run("still", ["500 keys 0x80", "900 keys 0", "1000 keys 0x4000", "1400 keys 0", "2000 btn 3"], 3500)
    knock, quiet, tone = max(abs(v) for v in seg(a, 0.49, 0.52)), rms(seg(a, 0.6, 0.85)), rms(seg(a, 2.8, 3.4))
    check(knock > 30 and quiet < 40 and tone > 500,
          f"the crank still: a key knocks (peak {knock}) but no tone (RMS {quiet:.0f}); SEL: the strings (RMS {tone:.0f})")


def crank():
    print("CRANK")
    a = run("crank", ["300 btn 3", "3000 btn 3"], 8000)
    on, coast, gone = rms(seg(a, 2.0, 2.9)), rms(seg(a, 3.05, 3.25)), rms(seg(a, 7.0, 7.9))
    check(on > 500 and coast > on * 0.3 and gone < 30,
          f"turning (RMS {on:.0f}); SEL: the wheel coasts on a moment (RMS {coast:.0f}), then silence (RMS {gone:.0f})")


def pitch():
    print("PITCH")
    lines, t = list(PLAIN), 1500
    for k in range(27):
        lines += [f"{t} keys {1 << k}", f"{t + 400} keys 0"]
        t += 500
    a = run("pitch", lines, t + 200)
    worst = 0.0
    for k in range(27):
        t0 = 1.5 + k * 0.5
        c = cents(freq(seg(a, t0 + 0.12, t0 + 0.38)), 53 + k)
        worst = max(worst, abs(c))
        if abs(c) > 4:
            print(f"    key {k}: {c:+.1f} cents")
    check(worst <= 4, f"27 keys F3..G5 within {worst:.1f} cents of the piano (scale off, PURE off)")


def open_string():
    print("OPEN")
    a = run("open", SETUP + ["800 btn 3", "1500 keys 0x80", "1900 keys 0"], 3500)
    f_key, f_open = freq(seg(a, 1.65, 1.85)), freq(seg(a, 2.5, 3.2))
    c = cents(f_open, 67)
    check(abs(c) <= 4 and abs(cents(f_key, 60)) <= 4,
          f"LET GO OPEN: C4 ({f_key:.1f} Hz) played, let go: the open string, G4 ({f_open:.1f} Hz, {c:+.1f} cents)")


def dog():
    print("DOG")
    loose = run("dog_loose", ["300 btn 6", "350 btn 6", "400 btn 6", f"450 enc {K1} -30", "500 btn 8", f"550 enc {K3} -20",
                              "700 btn 3"], 3500)
    tight = run("dog_tight", ["300 btn 6", "350 btn 6", "400 btn 6", f"450 enc {K1} 30", "500 btn 8", f"550 enc {K3} -20",
                              "700 btn 3"], 3500)
    a = rms([x - y for x, y in zip(seg(loose, 2.0, 3.0), seg(tight, 2.0, 3.0))])
    check(a > 600, f"TIRANT loose: the dog buzzes on (it adds RMS {a:.0f}); tight, with no strokes: it stays down")
    st = run("dog_strokes", ["500 btn 3"], 4500)
    w = [hf(seg(st, 2.0 + i * 0.01, 2.01 + i * 0.01)) for i in range(200)]
    w.sort()
    check(w[-10] > w[100] * 1.15, f"COUPS TWO: the buzz comes with the strokes (top {w[-10]:.0f} on them, {w[100]:.0f} between)")
    push = run("dog_push", ["300 btn 6", "350 btn 6", "400 btn 6", f"450 enc {K1} 30", "500 btn 8", f"550 enc {K3} -20",
                            "700 btn 3", "2500 btndown 3", "3500 btnup 3"], 5000)
    p0, p1, p2 = hf(seg(push, 1.8, 2.4)), hf(seg(push, 2.9, 3.4)), rms(seg(push, 4.2, 4.8))
    check(p1 > p0 * 1.15 and p2 > 500,
          f"hold SEL: the wrist pushes, the dog buzzes (top {p1:.0f}, before {p0:.0f}); let go: the crank turns on (RMS {p2:.0f})")


BUZZES = ["SOFT", "MEDIUM", "HARD", "PERCUSSIVE", "NASAL", "GRITTY", "WIRY", "GROWL", "FLUTTER", "FUZZ"]


def buzz():
    print("BUZZ")
    # every style, the dog loose (it buzzes all the time) against the dog held down: it must be there, and never too loud
    base = ["300 btn 6", "350 btn 6", "400 btn 6"]
    tight = run("buzz_tight", base + [f"450 enc {K1} 30", "700 btn 3"], 3200)
    t_hf = hf(seg(tight, 2.0, 3.0))
    for i, name in enumerate(BUZZES):
        a = run(f"buzz{i}", base + [f"450 enc {K1} -30", f"460 enc {K2} -10", f"470 enc {K2} {i}", "700 btn 3"], 3200)
        s = seg(a, 2.0, 3.0)
        diff = rms([x - y for x, y in zip(s, seg(tight, 2.0, 3.0))])
        peak = max(abs(v) for v in a)
        check(diff > (300 if name == "PERCUSSIVE" else 600) and peak <= 17500, f"BUZZ {name:10s} the dog heard (it adds RMS {diff:5.0f}; top {hf(s):4.0f} against {t_hf:.0f}), PEAK {peak}")
    # PERCUSSIVE: a short tick on each stroke, gone well before MEDIUM's rattle (the same strokes, the same RATTLE)
    def tail(i):
        a = run(f"buzz_tail{i}", ["300 btn 6", "350 btn 6", "400 btn 6", f"420 enc {K3} 50", f"460 enc {K2} -10",
                                  f"470 enc {K2} {i}", "500 btn 8", f"550 enc {K3} -10", f"560 enc {K3} 1", "700 btn 3"], 3200)
        w = [hf(seg(a, 2.0 + k * 0.005, 2.005 + k * 0.005)) for k in range(200)]
        floor = sorted(w)[20]
        return sum(1 for v in w if v > floor * 1.6)
    p, m = tail(3), tail(1)
    check(p < m * 0.6, f"PERCUSSIVE: the buzz lasts {p * 5} ms a second, MEDIUM {m * 5} ms (RATTLE long, ONE stroke a turn)")


def lfo_stroke():
    print("LFO STROKE")
    # STROKE at 0, the TIRANT tight-ish: no buzz; the LFO on STROKE (slow, deep): the strokes come and go, the dog with them
    base = ["300 btn 6", f"320 enc {E_SEL} 2", f"340 enc {K4} -50", f"360 enc {K1} 10"]
    off = run("lfo_stroke_off", base + ["700 btn 3"], 6000)
    on = run("lfo_stroke_on", base + ["400 btn 5", "420 btn 5", f"440 enc {K1} 4", f"460 enc {K2} -10", f"480 enc {K3} 50",
                                      "700 btn 3"], 6000)
    d = rms([x - y for x, y in zip(seg(on, 1.5, 5.5), seg(off, 1.5, 5.5))])
    check(d > 300, f"LFO on STROKE (STROKE 0): the wrist strikes by itself, the dog wakes (it adds RMS {d:.0f})")


def tuning():
    print("TUNING")
    # only the gros bourdon (G2 on a vielle in G/C), the melody lifted, PURE off; then EDIT TUNING: GROS up 12 semitones
    lines = ["100 btn 6", f"150 enc {E_SEL} 3", f"200 enc {K2} -50", f"220 enc {K3} -50", f"240 enc {K4} -50",
             "300 btn 4", f"320 enc {K4} 5", f"340 enc {K3} -50", "400 btn 7", f"420 enc {K4} -1", "500 btn 3",
             "3000 btn 6", f"3050 enc {E_SEL} 1", f"3100 enc {K1} 12"]
    a = run("tuning", lines, 6000)
    f0, f1 = peak_hz(seg(a, 2.0, 2.8), 60, 300), peak_hz(seg(a, 5.0, 5.8), 60, 300)
    check(abs(cents(f0, 43)) < 8 and abs(cents(f1, 55)) < 8,
          f"EDIT TUNING: the gros bourdon from G2 ({f0:.1f} Hz) up to G3 ({f1:.1f} Hz)")


def measure(name, a, t0, t1):
    s = seg(a, t0, t1)
    lev, peak, dc = rms(s), max(abs(v) for v in a), sum(s) / max(1, len(s))
    ok = peak <= 17500 and abs(dc) <= 300 and lev > 300
    check(ok, f"{name:14s} LEVEL {lev:6.0f}  PEAK {peak:6d}  DC {dc:+5.0f}")


def sounds():
    print("SOUNDS")
    phrase = [0x80, 0x800, 0x4000, 0x80000, 0x4000, 0x200, 0x80]
    for i, name in enumerate(FACTORY):
        lines = [f"100 enc {E_PRE} {i}", "300 btn 3"] if i else ["300 btn 3"]
        t = 2500
        for k in phrase:
            lines += [f"{t} keys {k}"]
            t += 350
        lines += [f"{t} keys 0"]
        a = run(f"sound{i}", lines, t + 2500)
        measure(name, a, 2.5, t / 1000)


def worst():
    print("WORST")
    lines = ["200 btn 6", f"220 enc {K2} 50", f"240 enc {K3} 50",
             "300 btn 6", f"320 enc {E_ALG} 3", f"340 enc {K2} 50", f"360 enc {K3} 50",
             "400 btn 6", f"420 enc {K1} -50", f"440 enc {K2} 50", f"460 enc {K3} 50", f"480 enc {K4} 50",
             "500 btn 6", f"520 enc {K1} 50", f"540 enc {K2} 50", f"560 enc {K3} 50", f"580 enc {K4} 50",
             "600 btn 4", f"620 enc {K3} 50",
             "700 btn 2", f"720 enc {K1} 50", f"740 enc {K2} 50", f"760 enc {K4} 50",
             "800 btn 5", "820 btn 5", f"840 enc {K1} 2", f"860 enc {K3} 50", f"880 enc {K2} 30",
             "900 btn 8", f"920 enc {K3} 4", f"940 enc {K4} 3",
             "1000 btn 10", "1050 btn 10", "1100 btn 3", "1500 keys 0x84880"]
    a = run("worst", lines + ["9000 keys 0", "9100 btn 3"], 14000)
    measure("EVERYTHING", a, 2.0, 9.0)


def peak_hz(x, lo=200, hi=700):
    """The strongest frequency between lo and hi (Goertzel, 1 Hz apart, the peak interpolated; no numpy)."""
    x = list(x)
    n = len(x)
    w = [0.5 - 0.5 * math.cos(2 * math.pi * i / (n - 1)) for i in range(n)]
    x = [v * wi for v, wi in zip(x, w)]

    def power(f):
        c = 2 * math.cos(2 * math.pi * f / FS)
        s1 = s2 = 0.0
        for v in x:
            s1, s2 = v + c * s1 - s2, s1
        return s1 * s1 + s2 * s2 - c * s1 * s2

    best = max(range(lo, hi), key=power)
    y0, y1, y2 = (math.log(power(best + d) + 1e-9) for d in (-1, 0, 1))
    return best + 0.5 * (y0 - y2) / (y0 - 2 * y1 + y2)


def latch():
    print("LATCH")
    base = PLAIN + ["1000 btn 10", "1050 btn 10"]
    on = run("latch", base + ["1100 btndown 10", "1900 btnup 10", f"2000 keys {1 << 12}", "2300 keys 0"], 4500)
    off = run("nolatch", base + [f"2000 keys {1 << 12}", "2300 keys 0"], 4500)
    a, b = rms(seg(on, 3.0, 4.2)), rms(seg(off, 3.0, 4.2))
    check(a > 300 and b < a / 50, f"hold ARP: the ARP plays on after the keys are let go (RMS {a:.0f}; unlatched, only the reverb tail: {b:.0f})")


def transpose():
    print("TRANSPOSE")
    lines = PLAIN + ["900 btn 11", f"950 enc {K2} 10", "1000 btn 13", f"1100 keys {1 << 12}", "1200 keys 0",
                     "1300 btn 13", "1400 btn 12", "3000 btn 7", f"3100 keys {1 << 21}", "3200 keys 0"]
    a = run("transpose", lines, 5200)
    f0, f1 = peak_hz(seg(a, 2.2, 2.6)), peak_hz(seg(a, 4.2, 4.6))
    c = 1200 * math.log2(f1 / f0)
    check(abs(c - 200) < 10, f"a key on GLO (D, the key was C): the SEQ from {f0:.1f} Hz to {f1:.1f} Hz, {c:+.0f} cents (want +200)")


build()
still()
crank()
pitch()
open_string()
dog()
buzz()
lfo_stroke()
tuning()
sounds()
worst()
latch()
transpose()
print("\n" + ("ALL PASSED" if not fails else f"{len(fails)} FAILED"))
sys.exit(1 if fails else 0)
