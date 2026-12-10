# ROSIN operator manual

## The idea in one minute

<p align="center"><img src="screenshots/boot.png" width="320" alt="The boot screen: one amber line turning round and round, leaving the circle and breaking into bursts of sharp teeth that fade, grains of rosin dust under them"></p>

ROSIN is a synth you **play like a hurdy-gurdy**, without sounding like one. A hurdy-gurdy is a box of strings with
a **wheel** inside, turned by a **crank**. The wheel is rubbed with **rosin** so that it grips the strings and makes
them sing, like an endless violin bow. The left hand plays the melody on **keys** that press small wooden tangents
against the **melody strings**; the other strings are **drones** that sound one note for as long as the wheel turns.
One drone, the **trompette**, runs over a loose little bridge called **the dog**: when the player jerks the crank, the
dog lifts and rattles on the wood, a loud rhythmic buzz. ROSIN keeps all of that and gives it synth engines instead
of strings.

```
                    SEL: the CRANK ─► the WHEEL (heavy: it speeds up, it coasts down)
                                        │      ▲ COUPS: the wrist's strokes in each turn
                                        ▼
 keys / MIDI / ARP / SEQ ─► SCALE ─► MELODY (+ a 2nd chanterelle) ─┐
                                    DRONES: gros, petit, mouche ───┼─► COTTON ─┬─► SPACE (reverb) ─┐
                                    TROMPETTE ─► the DOG (TIRANT) ─┘           │                   ├─► LIMITER ─► out
                                    the keys' KNOCK ───────────────────────────┴─► ECHO ───────────┘
```

**Nothing sounds until you turn the crank.** At power-on the wheel stands still: the keys only knock. Tap **SEL** and
the crank turns.

## What a hurdy-gurdy does that you might not expect

ROSIN copies these, because they are what make a hurdy-gurdy feel like one:

- **No wheel, no sound.** The strings only sing while the wheel rubs them. Start the crank and the wheel takes a moment
  to get up to speed (it is heavy); stop it and it **coasts** for about a second, the strings fading with it. The keys
  still knock when the wheel stands: you can hear your fingers.
- **The melody string never stops either.** Let go of a key and its tangent falls away: the melody string sounds
  **open**, its own note, under nothing. Players use that open note all the time. That is **LET GO: OPEN**.
- **The keys knock.** Every key is a little piece of wood hitting a string: a soft *tock* on each new note, and a
  softer one when it falls back. That is **KEYS**.
- **The dog and the wrist.** The crank is turned evenly, and at chosen points of each turn the wrist gives it a short
  jerk (a *coup de poignet*). The wheel jumps ahead for a moment, the trompette string pushes the dog up, and it
  buzzes. The pattern of jerks is the hurdy-gurdy's rhythm section. That is **COUPS** and **STROKE**. Every dog
  sounds a little different, by its wood, its weight, its string: that is **BUZZ**.
- **The tirant.** A small peg pulls the dog down. Loose, it buzzes at the slightest push (or all the time); tight, only
  the hardest strokes wake it. That is **TIRANT**.
- **Drones on or off the wheel, and retuned.** Each drone string can be lifted off the wheel by hand: players pick
  which drones sound to fit the key of the tune, and turn a peg to retune one. That is the **STRINGS** and **TUNING**
  pages.
- **Cotton.** Players wrap a little cotton round each string where it touches the wheel: more cotton, a softer, rounder
  sound. That is **COTTON**.
- **A hand is never quite even.** Each turn of the crank swells a little. ROSIN does that by itself.
- **Every country built its own.** The French vielle, the Hungarian tekerő, the Galician zanfona, the Ukrainian lira,
  the medieval organistrum: different strings, different tunings, different ways of playing. That is the **TYPE** and
  its **TUNING**.

## The first minute

1. Play a key: only a knock. The wheel stands (the picture says THE WHEEL STANDS).
2. Tap **SEL**: the crank turns. The drones come in and the melody string sounds **open** (G on the vielle in G/C).
3. Play a melody. Every turn of the crank, the **dog** buzzes twice (COUPS: TWO): the red ticks round the wheel on HOME.
4. Turn knob 3 on HOME (**COUPS**): ONE, THREE, SWING, CHATTER... each a different rhythm. Knob 4 (**A TURN**): how many
   beats one turn of the crank takes.
5. **Hold SEL** while the crank turns: the wrist pushes, the dog buzzes as long as you hold. Let go: it turns on.
6. Tap **SEL** again: the wheel coasts to a stop.
7. Turn knob 1 (**TYPE**) and knob 2 (**TUNING**). **PRESETS** browses the 8 sounds. **SAVE** keeps yours in a USER slot.

## The buttons

| Button | What it does |
| --- | --- |
| **HOME** | TYPE, TUNING, COUPS, A TURN. The picture: the wheel turning with the crank, the strokes round its rim, the dog; the type, its tuning, the melody's note, the four drone strings. |
| **EDIT** | Five pages (EDIT again to go round, or turn SELECT): **MELODY**, **DRONES**, **DOG**, **STRINGS**, **TUNING**. |
| **ENV** | The melody: ATTACK, RELEASE, KEYS (their knock), LET GO. |
| **FX** | SPACE (the size of the room), REVERB (how much), ECHO TIME, ECHO (how much, and how many repeats). |
| **LFO** | TARGET, RATE, DEPTH, SHAPE. LFO again: on / off. |
| **ARP** | PATTERN, RATE, RANGE, GATE. ARP again: on / off. **Hold ARP: LATCH**. |
| **SEQ** | The sequencer and the motion lanes. Hold SEQ: clear the notes. |
| **GLO** | KEY, SCALE, SCALE ON / OFF, PURE. GLO again: TEMPO, CONCERT, MIDI CH, SYNC. On GLO, the keys choose the KEY. |
| **SEL** | **The CRANK**: tap to start it, tap again to stop it (the wheel coasts down). **Hold it while the crank turns**: the wrist pushes, the dog buzzes as long as you hold. The SEL light glows while the crank turns and blinks once a turn. While recording notes with the transport stopped: a rest. |
| **OCT− / OCT+** | The keyboard's octave (−2 .. +2), the open melody string with it. The drones stay where they are. |
| **PLAY** | Starts and stops the SEQ and the motion lanes. While it runs, the crank's turns stay on its beats. |
| **REC** | Records notes into the SEQ, and with PLAY running, knob moves into the motion lanes. Hold REC: clear the motion. |

| Encoder | |
| --- | --- |
| **SELECT** | The EDIT page: MELODY, DRONES, DOG, STRINGS, TUNING |
| **ALGORITHM** | The engine of the melody (on the MELODY page) or of the drones (on the others) |
| **PRESETS** | The sounds: 8 factory, 8 USER |

## HOME: the type, the tuning, the crank

<p align="center"><img src="screenshots/still.png" width="320" alt="HOME with the crank still: the wheel grey, THE WHEEL STANDS; TYPE VIELLE, TUNING G/C, COUPS TWO, A TURN 1 BEAT"> <img src="screenshots/home.png" width="320" alt="HOME with the crank turning: the wheel amber with its handle, the melody's note G4 and the second chanterelle's, the four drone notes G2 C3 G3 C4"></p>

- **TYPE** (knob 1): the kind of hurdy-gurdy. Turning it brings its first tuning and its way of playing: its COUPS,
  how tight its dog is (TIRANT), its STROKE, BUZZ and RATTLE, and how fast its crank turns.
- **TUNING** (knob 2): that type's tunings. Each sets the **key**, the **open melody string**, the four **drone strings**
  (and which start lifted off the wheel), and the **second chanterelle**. The tunings are approximations: real
  instruments differ from maker to maker and from player to player.
- **COUPS** (knob 3): the wrist's strokes in each turn of the crank. OFF (an even crank, the dog stays down unless the
  TIRANT is loose), ONE, TWO, THREE, FOUR, SIX, SWING (long-short), OFFBEAT, GALLOP (long-short-short), CHATTER (eight
  strokes, strong and light: a busy, Hungarian-style rattle), RANDOM (a new pattern every turn).
- **A TURN** (knob 4): how many beats one turn of the crank takes, from 4 BEATS to 1/2 BEAT. The strokes follow the
  turns, so this sets how fast the rhythm goes at a tempo.

The picture: the **wheel** (amber when it turns, grey when it stands) with its spokes and the crank's handle going round;
the **strokes** as ticks round the rim, red while the dog buzzes; the **dog** on the right, lifting when it buzzes. Then
the type, where it comes from and its tuning; the **melody's note** (white with OPEN when the string sounds open, blue
when a key stops it) and the second chanterelle's in green; the **four drone strings**' notes (dim when lifted, a dash
when the type has no such string).

| TYPE | From | Its TUNINGS | Keys | Way of playing |
| --- | --- | --- | --- | --- |
| **VIELLE** | France | **G/C** (in C: melody G4, two chanterelles; drones G2, C3, G3; trompette C4), **G/C TROMPETTE D** (in G: the trompette up to D, the petit bourdon lifted), **D/G** (in G: melody D4 and D5 an octave apart; drones D2, G2, D3; trompette G3) | chromatic | TWO strokes, a MEDIUM buzz |
| **TEKERO** | Hungary (tekerő) | **A/D** (in D: melody A4; drones A2, D3, A3; trompette D4), **G/C** | chromatic | CHATTER, a loose dog, hard strokes, a HARD buzz: always buzzing |
| **ZANFONA** | Galicia | **SOL-SOL** (in C: two melody strings on G4; bordón G2, bordonciño C3, the rhythm string G3; no mouche), **SOL-RE** (the second melody string a fifth up, on D5: every note in parallel fifths) | chromatic | SWING, a GRITTY buzz |
| **LIRA** | Ukraine | **IN C**, **IN D** (one melody string on the fifth, G4 or A4; two drones a fifth apart; no trompette) | diatonic | no strokes, no dog: a singer's instrument |
| **ORGANISTRUM** | Santiago de Compostela | **C-G-C** (the medieval ancestor: the keys stop two strings at once, C4 and G3 under it in parallel fifths, over a C3 drone; no trompette) | diatonic | a slow crank (2 BEATS a turn) |
| **MODERN** | electric | **G/C LOW G**, **D/G LOW D** (as the vielle, with the second chanterelle an octave down, like a modern three-chanterelle instrument) | chromatic | FOUR strokes, a FUZZ buzz |

On a **diatonic** type the keyboard plays the type's own major scale (the scale TYPE'S OWN, GLO), as the lira's and the
organistrum's keyboards do. Choose another scale, or switch the scale off, to play every key.

## EDIT: MELODY

<p align="center"><img src="screenshots/melody.png" width="320" alt="EDIT MELODY: two cycles of the FRICTION engine's wave, + CHANTER; ENGINE, PRESSURE, GRIT and CHANTER"></p>

The melody (and its second chanterelle) has one engine, the drones another. **ALGORITHM** changes the engine of the
melody on this page. None of them is a string: they are synth sounds chosen to sit well over a drone.

| Engine | Knob 2 | Knob 3 | Sound |
| --- | --- | --- | --- |
| **FRICTION** | PRESSURE: how hard the bow presses (a rounder or a crunchier corner) | GRIT: how unevenly the string catches (rosin), and the breath of noise at each slip | Stick and slip: a saw that catches and lets go. The closest to a bowed string, never quite steady |
| **PHASE** | DEPTH: how far a sine is bent (Casio CZ-style phase distortion) | SHAPE: from a bent saw to a bent pulse | From soft and round to bright and nasal, no filter |
| **FORMANT** | VOWEL: where the formant sits (1 to 12 times the note) | NARROW: the formant's pulses, wide to thin | A buzz with a vowel in it: oo, aa, ee, nasal |
| **SWARM** | SPREAD: five saws apart, up to ±25 cents | BRIGHT: a low-pass that follows the note | Wide, shimmering, beating by itself |
| **FM** | DEPTH: how much the modulator bends the carrier | RATIO: 1:0.5 .. 1:7 | Bells, reeds, metal, hollow |

The strings get brighter and a little louder when the wheel turns faster: on every stroke they swell too.

**CHANTER** (knob 4): the second chanterelle. On a hurdy-gurdy each key presses all the melody strings at once, so a
second string always follows the first, a fixed distance away: **ONE** (no second string), **UNISON** (a hair apart: it
shimmers), **OCTAVE UP**, **OCTAVE DOWN**, **FIFTH UP** (the zanfona's sol-re), **FIFTH DOWN** (the organistrum).

## EDIT: DRONES

<p align="center"><img src="screenshots/drones.png" width="320" alt="EDIT DRONES: two cycles of the drones' FRICTION wave; ENGINE, PRESSURE, GRIT and COTTON"></p>

The drones' engine, the same five as the melody (**ALGORITHM** changes it on this page, the DOG page and the STRINGS
page). The trompette plays through it too, before the dog.

**COTTON** (knob 4): the cotton wound round the strings, for all of them, the melody too: **BARE** (bright, every edge)
to woolly and soft. A woollier sound is a little quieter; ROSIN gives some of it back.

## EDIT: DOG

<p align="center"><img src="screenshots/dog.png" width="320" alt="EDIT DOG: one turn of the crank, the wheel's speed with two bumps (the strokes), the TIRANT's dotted line, red where the speed is above it, the BUZZ's shape top right; TIRANT, BUZZ, RATTLE and STROKE"></p>

The trompette's buzzing bridge, and the wrist that wakes it.

- **TIRANT** (knob 1): how tightly the dog is held down. **LOOSE**: it buzzes even with an even crank, all the time.
  **TIGHT**: only the hardest strokes lift it. In between, the strokes decide.
- **BUZZ** (knob 2): how the dog sounds. Ten styles, below. Every one is the bridge slapping the wood once a period
  of the trompette string, so the buzz always has the trompette's pitch: none of them is a drum.
- **RATTLE** (knob 3): how long it goes on rattling after a stroke, 5 ms to 700 ms. Short: a crisp *tk*; long: a
  growl that rides across the beat.
- **STROKE** (knob 4): how hard the wrist jerks the crank, how far the wheel jumps ahead on each stroke.

| BUZZ | What it sounds like |
| --- | --- |
| **SOFT** | A round, woody hum: wide and dark, it swells in gently. Under a quiet melody. |
| **MEDIUM** | The classic rattle: a clear buzz with a little crack on each slap. Where to start. |
| **HARD** | A bright snarl: narrow, every slap cracks, it is up at once. Cuts through anything. |
| **PERCUSSIVE** | A short, sharp, pitched tick as each stroke begins, gone in about 40 ms whatever the RATTLE: the rhythm without the drone of the buzz. With a loose TIRANT and no strokes, one tick a turn. |
| **NASAL** | Thin and in the nose: only the middle of the buzz, like a kazoo. |
| **GRITTY** | A rasp: noise in it all the time, and each slap a little early or late. Rough, old, dusty. |
| **WIRY** | A metal sizzle: very narrow, very bright, its crack rings on. |
| **GROWL** | The dog slaps every other period: the buzz an octave below the trompette, dark and heavy. |
| **FLUTTER** | The dog bounces twice in each period: a busier, fluttering buzz. |
| **FUZZ** | An octave fuzz: the trompette folded up an octave and driven hard, the slaps riding on it. Electric. |

The picture is **one turn of the crank**: the wheel's speed through it (white), with a bump at every stroke; the
**TIRANT** as a dotted line. Where the speed goes above the line, the dog lifts: those parts are red. Turn TIRANT and
STROKE and watch the red grow or shrink. A blue line follows the crank while it turns; **BZZ** lights while the dog
buzzes. Top right, a little drawing of the **BUZZ**'s shape (two periods of it), red while the dog buzzes. A type with
no trompette (LIRA, ORGANISTRUM) says so: its dog is silent.

**Hold SEL** while the crank turns: the wrist pushes as hard as it can, for as long as you hold, past any TIRANT.

## EDIT: STRINGS

<p align="center"><img src="screenshots/strings.png" width="320" alt="EDIT STRINGS: the open melody string G4 on top, then G2, C3, G3, C4 as coloured strings, thick to thin, the dog under the trompette; GROS, PETIT, MOUCHE and TROMP"></p>

The four drone strings, each with its level: **GROS** (gros bourdon, the lowest), **PETIT** (petit bourdon), **MOUCHE**,
**TROMP** (the trompette, over the dog: it starts at 44%, under the others, as its dog is loud). Turn one down to 0: it
is **LIFTED** off the wheel, as a player hooks a drone away to fit the key of a tune. Each row shows the string's note
(change it on the TUNING page). **NONE**: this type has no such string.

The picture: the open melody string on top (blue), then the drones, the lower the thicker, lit by how loud they sound
now; a lifted string is dashed. The dog sits under the trompette and jumps when it buzzes.

## EDIT: TUNING

<p align="center"><img src="screenshots/tuning.png" width="320" alt="EDIT TUNING: the drone strings as coloured dots on a line of pitches from C1 to C7, a ring where the gros bourdon was before it was moved, the keyboard's range in blue; GROS F2 4TH, PETIT C3 TONIC, MOUCHE G3 5TH, TROMP D4"></p>

Each drone string's note, if you want to change it: **GROS**, **PETIT**, **MOUCHE**, **TROMP**. A TUNING (HOME) sets them
as that tuning has them; here you can move any of them, a semitone at a time, from three octaves under the key's tonic
to an octave over it. The row shows the note, and its name against the tonic where it has a simple one (**TONIC**,
**5TH**, **4TH**, **3RD**, **MIN 3RD**): those sound settled under the melody; the others rub, which can be lovely too.
A string you move while it sounds slides to its new note, as a peg turned by hand. With **PURE** on (GLO), every note
here is tuned pure against the tonic.

The picture: the strings as dots on a line of pitches, C1 to C7, each in its colour (dim when lifted off the wheel); a
**ring** marks where the TUNING had a string you moved. The scale's notes are ticks, the keyboard's range is blue, the
open melody string a white dot on it. Turning TUNING (or TYPE) on HOME puts every string back to that tuning's notes.

## ENV: the melody

<p align="center"><img src="screenshots/env.png" width="320" alt="ENV MELODY: a knock, then the note, then THE OPEN STRING; ATTACK, RELEASE, KEYS and LET GO"></p>

- **ATTACK**: how fast a note speaks (how quickly the wheel grips the string).
- **RELEASE**: how fast it fades with LET GO STOP.
- **KEYS**: the knock of the keys, from **SILENT** up. It knocks on every new key, softer when a key falls back, and it
  knocks even when the crank stands still.
- **LET GO**: what happens when no key is held. **OPEN**: the melody string sounds open, its own note (the real
  hurdy-gurdy). **HOLD**: the last note goes on. **STOP**: the melody strings are lifted off the wheel, silence; only the
  drones go on.

The picture: the knock, the attack, the note, and what comes after (white: the open string takes over).

## FX

<p align="center"><img src="screenshots/fx.png" width="320" alt="SPACE: the room's arch and the echo's repeats; SPACE, REVERB, ECHO TIME and ECHO"></p>

**SPACE**: a room to a church (the reverb's size and its tail). **REVERB**: how much. **ECHO TIME** (1/16 to 1/2, at the
tempo) and **ECHO**: how much, and the more, the more repeats. They run in parallel, after the strings and the dog.

## LFO

<p align="center"><img src="screenshots/lfo.png" width="320" alt="LFO ON: a sine wave and a dot where the LFO is; TARGET, RATE, DEPTH and SHAPE"></p>

**TARGET**: **VIBRATO** (the keys shaken: half a semitone at most), **TIMBRE** (both engines' knob 2), **CRANK** (the hand
speeding up and slowing down: the strings swell and the dog wakes on the fast parts), **TIRANT** (the dog's peg
tightening and loosening: the buzz comes and goes by itself), **STROKE** (the wrist striking harder and softer: the
strokes swell and fade, waking the dog on some and not on others; with STROKE at 0, the LFO alone makes them), **DRONES** (their level swells and fades). **RATE**
0.02–10 Hz, **DEPTH**, **SHAPE** (SINE, TRIANGLE, SQUARE, RANDOM). LFO again: on / off.

## ARP

<p align="center"><img src="screenshots/arp.png" width="320" alt="ARP ON: the held notes as steps, the one sounding lit; PATTERN, RATE, RANGE and GATE"></p>

**PATTERN** (UP, DOWN, UP DOWN, RANDOM, AS PLAYED), **RATE**, **RANGE** (1 to 3 octaves), **GATE**. ARP again: on / off.
The arpeggio plays the melody strings, so it only sounds while the crank turns; with LET GO OPEN, the open string
sounds in the gaps.

**Hold ARP: LATCH** (the title says ARP  LATCH; it also turns the ARP on). Let go of the keys: the arpeggio goes on, and
both your hands are free for the crank and the knobs. The next notes you play, once every key is up, start a new
arpeggio. Hold ARP again: LATCH off. LATCH is saved with the sound.

## SEQ and the motion lanes

<p align="center"><img src="screenshots/seq.png" width="320" alt="SEQ running: five notes and two motion lanes; RATE, GATE, LENGTH and MOTION"></p>

**REC** with the transport stopped, then keys: notes, one step each (**SEL**: a rest). **PLAY**. With PLAY running and REC
on, every knob you turn is recorded into one of **4 motion lanes** and played back on every pass: record the TIRANT, the
STROKE, the COUPS... RATE (1/8, 1/16, 1/32), GATE, LENGTH (1–32), MOTION (OFF, HALF, AS RECORDED, DOUBLE, BACKWARDS).
While PLAY runs, the crank's turns lock to its beats, so the dog's strokes land on the sequence. The SEQ and the motion
are not saved with the sound.

## GLO: the key, the scale, PURE and CONCERT

<p align="center"><img src="screenshots/glo.png" width="320" alt="GLO: the key C and the scale TYPE'S OWN on a keyboard, PURE lit; KEY, SCALE, SCALE ON and PURE"> <img src="screenshots/glo2.png" width="320" alt="GLO 2: TEMPO, CONCERT, MIDI CH and SYNC"></p>

- **KEY**: the tonic. The drones and the open melody string are tuned to it. A TUNING sets it; change it afterwards to
  move the whole instrument.
- **The keyboard on GLO chooses the KEY** (on the GLO pages only: the keys play no notes there). The strings retune, and
  the **SEQ and the ARP move with it**, by the nearest way. The footer says how far they moved.
- **SCALE**: 49 scales. The first, **TYPE'S OWN**, is the keyboard of the TYPE: chromatic (every key) or, on the LIRA
  and the ORGANISTRUM, diatonic. The rest are BUOY's 48 (the classics, the modes, pentatonics, ragas, maqam-like,
  Japanese, just intonation...).
- **SCALE ON / OFF**: ON, every key plays the nearest note of the scale (no wrong notes), the very last step after the
  keys, MIDI, the ARP and the SEQ. **OFF: every key plays exactly the note it is.**
- **PURE**: each melody note tuned as a pure interval against the drones, and the drones and the open string pure
  against the tonic: no beating. OFF: the piano's tuning.
- **GLO 2**: **TEMPO** (the crank follows it), **CONCERT** (the whole instrument ±50 cents), **MIDI CH**, **SYNC**
  (AUTO: a MIDI clock leads; INTERNAL: ROSIN's own tempo).

## The sounds

| | |
| --- | --- |
| **FIRST TURN** | VIELLE in G/C: friction strings, two strokes a turn. Where to start. |
| **BOURBON ROAD** | VIELLE in D/G: a phase-distortion melody in octaves, three strokes a turn, a bigger room. |
| **THE DOG BARKS** | TEKERO in A/D: the dog loose and chattering, swarm drones. |
| **SOL E RE** | ZANFONA in sol-re: a formant melody in parallel fifths, phase drones, a swing and an echo. |
| **STEPPE SONG** | LIRA in C: a gritty friction melody with cotton, a slow vibrato, no dog. |
| **PILGRIM STONE** | ORGANISTRUM: a swarm melody in fifths over an FM drone, a slow crank, a church. |
| **WOOL AND GUT** | VIELLE in G/C: lots of cotton, soft pressure, no strokes, an echo. |
| **ELECTRIC HAND** | MODERN: a bright phase melody over FM drones, four hard strokes, an octave FUZZ, the LFO working the tirant. |

## Safe for your ears

The output goes through a DC blocker, a peak limiter and a soft ceiling at about −6 dB. The sound check
(`tests/sound_check.py`) plays everything turned up at once (every string, a loose dog at full stroke, the room, the echo,
the LFO, a fast arp): the peak stays under the ceiling. The HOME light comes on while the limiter is pulling hard.

## MIDI

Notes in (on MIDI CH) play the melody; the keys go out. **CC 1** (mod wheel): LFO depth. **CC 20**: TIRANT. **CC 21**:
STROKE. **CC 22**: BUZZ. **CC 23**: COTTON. **CC 80**: the crank (64 and up: it turns). **CC 81**: the wrist pushes (64 and
up: held). CC 7: the volume. Program change: the sound. Clock in: the tempo and the transport (SYNC AUTO).
