# Changelog

## 0.0.3

- The boot screen: the line under the name is gone; only the logo, ROSIN and the version remain (the screenshots,
  the README and the Firmware Hub card with it).

## 0.0.2

- **BUZZ**: the dog's sound, ten styles (EDIT DOG, knob 2, where DOG was): **SOFT** (a round, woody hum that swells
  in), **MEDIUM** (the classic rattle), **HARD** (a bright snarl), **PERCUSSIVE** (a short, pitched tick as each stroke
  begins, whatever the RATTLE), **NASAL** (thin, like a kazoo), **GRITTY** (a rasp, never quite even), **WIRY** (a metal
  sizzle), **GROWL** (an octave down), **FLUTTER** (the dog bouncing twice a period), **FUZZ** (an octave fuzz). Every one
  is pitched at the trompette: none is a drum. Their levels are matched.
- The EDIT DOG page draws the BUZZ's shape, top right, red while the dog buzzes.
- **The trompette is quieter**: its dog about 6 dB down, and its string starts at 44% (60% before). Turn TROMP up on
  EDIT STRINGS for more.
- **STROKE as an LFO TARGET**: the wrist striking harder and softer by itself, the dog waking on some strokes and not on
  others (with STROKE at 0, the LFO alone makes them).
- **EDIT TUNING**, a fifth EDIT page: each drone string's note (GROS, PETIT, MOUCHE, TROMP), a semitone at a time, from
  three octaves under the tonic to an octave over it. The row names the interval (TONIC, 5TH, 4TH, 3RD, MIN 3RD); the
  picture shows the strings on a line of pitches, with a ring where the TUNING had a string you moved. A TUNING on HOME
  sets them all back. The sounds saved in USER slots by a 0.0.1 build start fresh (their layout changed).
- Each TYPE brings its own BUZZ: VIELLE MEDIUM, TEKERO HARD, ZANFONA GRITTY, MODERN FUZZ.
- CC 22 chooses the BUZZ.
- The sound check: every BUZZ heard and under the ceiling, their levels within a few dB; PERCUSSIVE shorter than
  MEDIUM; the LFO on STROKE wakes the dog; EDIT TUNING moves a drone.

## 0.0.1

The first ROSIN, on Dinghy (taken from SKIRL 0.0.2's platform): a synth played like a hurdy-gurdy, not sounding like
one. See [the operator manual](docs/OPERATOR-MANUAL.md).

- **The crank**: silence at power-on. **SEL** starts it: the wheel speeds up (it is heavy) and the strings start to
  speak; SEL again: it coasts to a stop in about a second. **Hold SEL** while it turns: the wrist pushes, the dog buzzes
  as long as you hold. **A TURN**: how many beats one turn takes (4 BEATS .. 1/2 BEAT), at the tempo; while PLAY runs,
  the turns lock to its beats. A hand is never quite even: each turn swells a little.
- **The dog**: the trompette string on a loose bridge. **COUPS**, the wrist's strokes in each turn (OFF, ONE, TWO,
  THREE, FOUR, SIX, SWING, OFFBEAT, GALLOP, CHATTER, RANDOM); the wheel jumps ahead on each, and when it runs faster than
  the **TIRANT** allows, the dog lifts and buzzes at the trompette's pitch. **DOG** (a soft rattle to a bright snarl),
  **RATTLE** (5 ms .. 700 ms), **STROKE** (how hard). The EDIT DOG page draws one turn: the wheel's speed, the TIRANT's
  line, red where it buzzes.
- **6 types and their tunings**: VIELLE (G/C, G/C TROMPETTE D, D/G), TEKERO (A/D, G/C), ZANFONA (SOL-SOL, SOL-RE), LIRA
  (IN C, IN D; diatonic), ORGANISTRUM (C-G-C; diatonic, parallel fifths), MODERN (G/C LOW G, D/G LOW D). A tuning sets
  the key, the open melody string, the four drones, which start lifted, and the second chanterelle; a type its keyboard
  and its way of playing.
- **The melody**: one voice, the newest key on top. **LET GO: OPEN** (the open string sounds, as on the real
  instrument), HOLD or STOP. **KEYS**: their knock, even with the wheel still. **CHANTER**: a second chanterelle, ONE,
  UNISON, OCTAVE UP / DOWN, FIFTH UP / DOWN.
- **The strings**: GROS, PETIT, MOUCHE, TROMPETTE, each with its level, or LIFTED off the wheel. **COTTON** on all of
  them, bare to woolly.
- **Five engines**: FRICTION (stick and slip: PRESSURE, GRIT), PHASE (CZ-style phase distortion: DEPTH, SHAPE), FORMANT,
  SWARM, FM. The strings swell and brighten with the wheel's speed.
- The LFO's targets: VIBRATO, TIMBRE, CRANK, TIRANT, DRONES. The ARP (LATCH), the SEQ and its motion lanes, the scales
  (TYPE'S OWN first), PURE, CONCERT, GLO's keys choosing the KEY, SPACE and a tempo ECHO, 8 sounds and 8 USER slots, as
  in SKIRL.
- MIDI: CC 20 TIRANT, 21 STROKE, 22 DOG, 23 COTTON, 80 the crank, 81 the wrist's push.
- The sound check: silence until the crank turns, the coast down, the tuning of every key, the open string, the dog
  (loose, tight, on the strokes, the push), every sound and everything turned up at once under the limiter.
