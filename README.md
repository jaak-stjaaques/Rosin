# ROSIN

<p align="center">
  <img src="docs/screenshots/boot.png" width="320" alt="ROSIN boot screen: one amber line turning round and round, leaving the circle and breaking into bursts of sharp teeth that fade, grains of rosin dust under them">
  <img src="docs/screenshots/home.png" width="320" alt="HOME page: the wheel turning with the crank, the strokes round its rim; VIELLE, FRANCE, G/C; the melody's note; the four drone strings; TYPE, TUNING, COUPS, A TURN">
</p>
<p align="center">
  <img src="docs/screenshots/dog.png" width="320" alt="EDIT DOG page: one turn of the crank, the wheel's speed with a bump at each stroke, the TIRANT's line, red where the dog buzzes, the BUZZ's shape; TIRANT, BUZZ, RATTLE, STROKE">
  <img src="docs/screenshots/strings.png" width="320" alt="EDIT STRINGS page: the melody string and four drone strings, thick to thin, the dog under the trompette; GROS, PETIT, MOUCHE, TROMP">
</p>

> [!WARNING]
> Tested on a real FM-1, but use at your own risk.

ROSIN is a synth you **play like a hurdy-gurdy**, without sounding like one, on the **M‑VAVE FM‑1**: a wheel that only
sounds while the crank turns, melody strings stopped by the keys over drones, and a **trompette** string on a loose
bridge, **the dog**, that buzzes when the wrist jerks the crank. Synth engines instead of strings. *Rosin*: what makes
the wheel grip, and the strings sing.

- **The crank**: nothing sounds at power-on. **SEL** starts the crank: the heavy wheel speeds up and the strings start to
  speak. SEL again: it coasts to a stop. **Hold SEL** while it turns: the wrist pushes, the dog buzzes as long as you
  hold.
- **The dog**: **COUPS** (the wrist's strokes in each turn: ONE, TWO, THREE, SWING, GALLOP, CHATTER, RANDOM...),
  **STROKE** (how hard), **TIRANT** (how tightly the dog is held down: loose, it buzzes all the time), **BUZZ** (ten
  styles, all pitched, none a drum: SOFT, MEDIUM, HARD, PERCUSSIVE, NASAL, GRITTY, WIRY, GROWL, FLUTTER, FUZZ),
  **RATTLE** (how long it goes on). A picture of one turn shows where it buzzes.
- **6 types of hurdy-gurdy and their tunings**: VIELLE (France: G/C, G/C TROMPETTE D, D/G), TEKERO (Hungary: A/D, G/C),
  ZANFONA (Galicia: SOL-SOL, SOL-RE), LIRA (Ukraine, diatonic: IN C, IN D), ORGANISTRUM (the medieval one, in parallel
  fifths), MODERN (three chanterelles). Each sets the strings, the key, the keyboard and the way of playing.
- **The little things**: the melody string sounds **open** when you let go of a key; the **keys knock**, even with the
  wheel still; a **second chanterelle** (unison, octave, fifth); each drone **on the wheel or lifted off**, and
  **retuned** to any note (EDIT TUNING); **COTTON** on
  the strings; a hand that is never quite even; **A TURN**, the crank at the tempo, locked to the SEQ's beats.
- **Five engines**, one for the melody, one for the drones: **FRICTION** (stick and slip, with grit), **PHASE** (CZ-style
  phase distortion), **FORMANT**, **SWARM**, **FM**.
- **The scale comes last, and can be switched off**: 49 scales (the first, TYPE'S OWN, is the type's keyboard). PURE,
  CONCERT.
- A reverb from a room to a church and a tempo echo; an LFO (VIBRATO, TIMBRE, CRANK, TIRANT, STROKE, DRONES); the ARP (LATCH:
  hold ARP); a 32-step SEQ with 4 lanes of recorded knob moves; 8 sounds and 8 USER slots. Every button does what it
  says; one page each.
- **Dinghy inside**: MIDI clock sync, MIDI in and out, USB audio, FM‑1 Mirror, the backup page.

[Read the operator manual](docs/OPERATOR-MANUAL.md) · [Credits and licenses](LICENSING.md) · [Changelog](CHANGELOG.md)

**Version 0.0.2** builds as `rosin_0.0.2.fwsc` (on the `build` branch; a tagged release: `rosin-0.0.2.fwsc`). The
host tests and the sound check pass.

## Build

ROSIN builds like [Dinghy](https://github.com/zvenson/dinghy), the platform it is written on: Python 3 with Pillow,
the JieLi toolchain (`tools/get_toolchain.sh`) and three files of the JieLi AC79 SDK, then `sh build.sh` (macOS:
through Docker). `sh tests/run_host.sh` runs ROSIN on your computer: the screens as PNG, the sound as WAV;
`python3 tests/sound_check.py` checks the crank, the tuning, the open string, the dog and every BUZZ, every sound and
the worst case.
Every push to `main` builds the package on GitHub and leaves it on the `build` branch. A release is a pull request that
raises the version and adds to the changelog: merging it tags it and publishes the release.

## Credits

ROSIN is written on [Dinghy](https://github.com/zvenson/dinghy) by zvenson (its platform, MIDI clock sync, MIDI,
mirror and backup kit), which carries the [Felucca](https://github.com/hugelton/Felucca) and
[SLOOP](https://github.com/isod89/sloop-fm1) platform work, as [SKIRL](https://github.com/jaak-stjaaques/Skirl) has
it. The scales, the ARP, the SEQ, the motion lanes and the look of the pages come from SKIRL,
[LARSEN](https://github.com/jaak-stjaaques/Larsen), [SINEFX](https://github.com/jaak-stjaaques/SineFx),
[SWELL](https://github.com/jaak-stjaaques/Swell), [LOOPHEADS](https://github.com/jaak-stjaaques/LOOPHEADS-public) and
[BUOY](https://github.com/jaak-stjaaques/BUOY). The screen font is [IBM Plex Mono](https://github.com/IBM/plex). The ideas
are the hurdy-gurdy players' and makers': the wheel and the rosin, the dog and the tirant, the coup de poignet, cotton on
the strings, the open string.

The firmware is distributed under [GPL-3.0-only](LICENSE). The [full credits](LICENSING.md) keep the upstream notices
and list the separately licensed assets.
