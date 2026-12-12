/* SPDX-License-Identifier: GPL-3.0-only */
/* ROSIN's sound. Everything here runs in the audio interrupt (or is set up for it by the main loop).
 *
 *   THE WHEEL      nothing sounds unless it turns. SEL starts the crank: the wheel speeds up (it is heavy), the
 *                  strings start to speak; SEL again: the wheel coasts down and the strings die with it. The crank
 *                  turns with the tempo (CRANK: turns a beat), a little unevenly, as a hand does.
 *   THE STROKES    the wrist jerks the crank on some points of each turn (COUPS): the wheel jumps ahead for a moment.
 *   THE DOG        the trompette string runs over a loose bridge, the dog. When the wheel jumps faster than the TIRANT
 *                  (the peg that holds the dog down) allows, the dog lifts and rattles on the soundboard: the buzz.
 *                  BUZZ: how it sounds (ten styles, buzz_styles[]); RATTLE: how long it goes on after a stroke;
 *                  STROKE: how hard the wrist jerks. Hold SEL while the crank turns: the wrist pushes, the dog buzzes.
 *   THE MELODY     the chanterelles: one voice, the newest key on top of the held ones. Let go and the key's tangent
 *                  falls away: the string sounds open again (LET GO: OPEN), or the note holds, or the strings are
 *                  lifted off the wheel (STOP). A second chanterelle may sound with it: in unison, an octave, a fifth.
 *                  The keys knock as they hit the strings (KEYS), even with the wheel standing still.
 *   THE DRONES     gros bourdon, petit bourdon, mouche, and the trompette: each on the wheel or lifted off it.
 *   THE ENGINES    not a string: FRICTION (stick and slip: a saw that catches and lets go, with grit), PHASE (a sine
 *                  bent out of shape, as Casio's CZ did), FORMANT (a buzz with a vowel in it), SWARM (five saws a
 *                  little apart), FM (two operators). The melody has one, the drones another.
 *   COTTON         the cotton wound round the strings where they touch the wheel: from bare and bright to woolly.
 *   THE SPACE      a reverb and a tempo echo, in parallel after the strings.
 *   THE LIMITER    last: a DC blocker, a peak limiter, a soft ceiling.
 *
 * Every number is an integer (no FPU): pitches in 1/256 semitone (Q8), levels Q15 (32768 = 1.0). The control rate is a
 * block of 16 frames; the voices run at the full 44.1 kHz. */
#include "rosin_tables.h"

#define SUB 16u
#define Q15 32767
#define NV 6u                                   /* voices: 0 the melody, 1 the second chanterelle, 2..5 the drones */
#define ND 4u                                   /* the drones: 0 gros bourdon, 1 petit bourdon, 2 mouche, 3 trompette */
#define DR_TROMP 3u
#define ECHO_N 65536u                           /* 1.49 s */
#define NSAW 5u

#ifdef DINGHY_HOST
#define POOL
#else
#define POOL __attribute__((section(".pool")))
#endif

static inline int32_t sinq(uint32_t ph)         /* 2^32 a cycle -> -32767..32767 */
{
    uint32_t i = ph >> 22, f = (ph >> 6) & 0xFFFFu;
    int32_t a = sine1k[i], b = sine1k[i + 1u];
    return a + (((b - a) * (int32_t)f) >> 16);
}
static inline int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline int32_t mul15(int32_t a, int32_t b) { return (int32_t)(((int64_t)a * b) >> 15); }
static inline int32_t softq(int32_t v)          /* tanh-like, Q15 in (+-4.0 = +-131072) -> Q15 out (+-32767) */
{
    v = clampi(v, -131072, 131071) + 131072;
    uint32_t i = (uint32_t)v >> 8, f = (uint32_t)v & 255u;
    int32_t a = soft_tab[i], b = soft_tab[i + 1u];
    return a + (((b - a) * (int32_t)f) >> 8);
}
static uint32_t rnd_next(uint32_t *s) { *s = *s * 1664525u + 1013904223u; return *s >> 16; }   /* 0..65535 */

static uint32_t pitch_inc(int32_t p)            /* a pitch (Q8 semitones) -> the phase step a 44.1 kHz frame */
{
    p = clampi(p, 0, 135 * 256);
    uint32_t oct = (uint32_t)p / 3072u, r = (uint32_t)p - oct * 3072u, i = r >> 2, f = r & 3u;
    uint32_t a = exp2_q30[i], ratio = a + (((exp2_q30[i + 1u] - a) * f) >> 2);
    return (uint32_t)(((uint64_t)INC_NOTE0 * ratio) >> 30) << oct;
}
static uint32_t pitch_hz_q8(int32_t p)          /* a pitch -> Hz (Q8) */
{
    p = clampi(p, 0, 127 * 256 + 255);
    uint32_t n = (uint32_t)p >> 8, f = (uint32_t)p & 255u;
    return (uint32_t)(((uint64_t)hz_q8[n] * exp2_q30[f >> 2]) >> 30);
}
static int32_t lpk_at(int32_t p)                /* a cutoff (Q8 pitch) -> a one-pole low-pass's coefficient (Q16) */
{
    p = clampi(p, 0, 136 * 256 - 1);
    uint32_t i = (uint32_t)p >> 6, f = (uint32_t)p & 63u;
    int32_t a = (int32_t)lp_k[i], b = (int32_t)lp_k[i + 1u];
    return a + (((b - a) * (int32_t)f) >> 6);
}

/* ============================================================================ the main loop's settings (published) */
enum { E_FRICTION, E_PHASE, E_FORMANT, E_SWARM, E_FM, ENGINES };
static const char *const engine_names[ENGINES] = {"FRICTION", "PHASE", "FORMANT", "SWARM", "FM"};
static const char *const timbre_names[ENGINES] = {"PRESSURE", "DEPTH", "VOWEL", "SPREAD", "DEPTH"};
static const char *const colour_names[ENGINES] = {"GRIT", "SHAPE", "NARROW", "BRIGHT", "RATIO"};
#define FM_RATIOS 10u
static const uint16_t fm_ratio_q8[FM_RATIOS] = {128, 256, 384, 512, 640, 768, 896, 1024, 1280, 1792};
static const char *const fm_ratio_names[FM_RATIOS] = {"1:0.5", "1:1", "1:1.5", "1:2", "1:2.5", "1:3", "1:3.5", "1:4", "1:5", "1:7"};

enum { LG_OPEN, LG_HOLD, LG_STOP, LET_GOS };
static const char *const letgo_names[LET_GOS] = {"OPEN", "HOLD", "STOP"};

/* the second chanterelle, stopped by the same keys as the first: so it follows it, a fixed distance away */
enum { CH_ONE, CH_UNISON, CH_OCT_UP, CH_OCT_DOWN, CH_FIFTH_UP, CH_FIFTH_DOWN, CHANTERS };
static const char *const chanter_names[CHANTERS] = {"ONE", "UNISON", "OCTAVE UP", "OCTAVE DOWN", "FIFTH UP", "FIFTH DOWN"};
static const int16_t chanter_q8[CHANTERS] = {0, 9, 3072, -3072, 1792, -1792};   /* (UNISON: 3.5 cents apart, it beats) */

/* the strokes of the wrist, in each turn of the crank: where (in 24ths of a turn) and how hard (1..3) */
enum { CP_OFF, CP_ONE, CP_TWO, CP_THREE, CP_FOUR, CP_SIX, CP_SWING, CP_OFFBEAT, CP_GALLOP, CP_CHATTER, CP_RANDOM, COUPS };
static const char *const coups_names[COUPS] = {"OFF", "ONE", "TWO", "THREE", "FOUR", "SIX", "SWING", "OFFBEAT", "GALLOP",
                                               "CHATTER", "RANDOM"};
#define CP_MAX 8u
static const uint8_t coups_at[COUPS][CP_MAX * 2] = {   /* (position, accent) pairs; accent 0 ends */
    {0},
    {0, 3},
    {0, 3, 12, 2},
    {0, 3, 8, 2, 16, 2},
    {0, 3, 6, 2, 12, 2, 18, 2},
    {0, 3, 4, 2, 8, 2, 12, 3, 16, 2, 20, 2},
    {0, 3, 16, 2},
    {12, 3},
    {0, 3, 12, 2, 18, 2},
    {0, 3, 3, 1, 6, 2, 9, 1, 12, 3, 15, 1, 18, 2, 21, 1},
    {0},                                        /* (RANDOM: drawn anew each turn from the 24ths of SIX) */
};

enum { LT_VIBRATO, LT_TIMBRE, LT_CRANK, LT_TIRANT, LT_STROKE, LT_DRONES, LFO_TARGETS };
static const char *const lfo_target_names[LFO_TARGETS] = {"VIBRATO", "TIMBRE", "CRANK", "TIRANT", "STROKE", "DRONES"};
enum { LS_SINE, LS_TRIANGLE, LS_SQUARE, LS_RANDOM, LFO_SHAPES };
static const char *const lfo_shape_names[LFO_SHAPES] = {"SINE", "TRIANGLE", "SQUARE", "RANDOM"};

/* the two parts: 0 the melody (and its second chanterelle), 1 the drones (the trompette too) */
static volatile uint32_t part_eng[2] = {E_FRICTION, E_FRICTION};
static volatile int32_t part_timbre[2] = {14000, 12000}, part_colour[2] = {12000, 12000};
static volatile int32_t melody_lvl = 26000, chanter2_lvl = 20000;
static volatile uint32_t letgo = LG_OPEN, chanter2 = CH_UNISON;
static volatile int32_t atk_step = 4000, rel_step = 400;
static volatile int32_t open_pitch = 67 * 256;  /* the melody string, open (no key) */
static volatile int32_t drone_target[ND] = {-1, -1, -1, -1};   /* Q8 (-1: that string is not there) */
static volatile int32_t drone_lvl[ND];          /* Q15 (0: lifted off the wheel) */
static volatile int32_t cotton_k = 50000;       /* COTTON: the low-pass over the strings (Q16; 65535 = bare) */
static volatile int32_t keys_lvl = 8000;        /* KEYS: the tangents' knock */
/* the crank */
static volatile uint32_t crank_on;              /* SEL: the hand turns it */
static volatile uint32_t crank_push;            /* SEL held while it turns: the wrist pushes (a long stroke) */
static volatile uint32_t crank_inc;             /* the turn's phase step a frame at full speed (2^32 a turn) */
static volatile int32_t spin_up = 120, spin_down = 40;   /* how fast the wheel gains and loses speed, Q15 a block */
static volatile uint32_t coups = CP_TWO;
static volatile int32_t stroke_q15 = 22000;     /* STROKE: how far the wheel jumps ahead (up to +90%) */
static volatile int32_t tirant_q15 = 42000;     /* TIRANT: the speed (x Q15) above which the dog lifts (0.85 .. 2.0) */
static volatile uint32_t buzz_style = 1;        /* BUZZ: how the dog sounds (buzz_styles[]) */

/* The BUZZ styles: the dog's sound. Every one is a slap of the bridge on the wood once a period of the trompette (so it
 * is pitched, never a drum): a pulse of some width, a crack of noise at the slap, a low-pass, and its own habits.
 *   duty    the pulse's width (Q16 of the period): wide is round, narrow is nasal and thin
 *   bright  the low-pass (Q15 coefficient a frame): dark .. open
 *   crack   the noise at each slap (Q15) and how fast it dies (Q15 a frame)
 *   rasp    noise all the time the dog is up, and the slap a little early or late (Q15)
 *   gain    its loudness (Q8), the styles matched by the sound check
 *   div     a slap every DIV periods: 1, or 2 (an octave down, a growl)
 *   flutter a second, weaker slap halfway through each period (the dog bouncing)
 *   fuzz    an octave fuzz: a triangle at the trompette's pitch, folded up an octave and driven into a soft
 *           clipper (x), the slaps riding on it
 *   nasal   only the middle: the low-pass minus a slower one
 *   rise    how slowly it lifts (the shift of the step: 0 at once .. 5 a soft swell)
 *   perc    a sharp start, then gone fast whatever the RATTLE: a pitched tick on each stroke */
typedef struct {
    uint16_t duty, bright, crack, crack_fall, rasp, gain;
    uint8_t div, flutter, fuzz, nasal, rise, perc;
} buzz_t;
enum { BZ_SOFT, BZ_MEDIUM, BZ_HARD, BZ_PERCUSSIVE, BZ_NASAL, BZ_GRITTY, BZ_WIRY, BZ_GROWL, BZ_FLUTTER, BZ_FUZZ, BUZZES };
static const char *const buzz_names[BUZZES] = {"SOFT", "MEDIUM", "HARD", "PERCUSSIVE", "NASAL", "GRITTY", "WIRY", "GROWL",
                                               "FLUTTER", "FUZZ"};
static const buzz_t buzz_styles[BUZZES] = {
    /*  duty   bright crack  fall   rasp   gain  div flut fuzz nasal rise perc */
    {32768, 1800, 0, 0, 0, 740, 1, 0, 0, 0, 5, 0},            /* SOFT: a round, woody hum */
    {22938, 11000, 16000, 27000, 0, 810, 1, 0, 0, 0, 1, 0},   /* MEDIUM: the classic rattle */
    {13107, 22000, 32767, 29000, 0, 1020, 1, 0, 0, 0, 0, 0},  /* HARD: a bright snarl */
    {16384, 19000, 32767, 30500, 0, 1450, 1, 0, 0, 0, 0, 1},  /* PERCUSSIVE: a short, pitched tick per stroke */
    {6554, 21000, 8000, 26000, 0, 1400, 1, 0, 0, 1, 1, 0},    /* NASAL: thin and in the nose */
    {19661, 16000, 20000, 28000, 14000, 810, 1, 0, 0, 0, 1, 0},   /* GRITTY: a rasp, never quite even */
    {3932, 30000, 12000, 31600, 0, 2200, 1, 0, 0, 0, 1, 0},   /* WIRY: a metal sizzle, long */
    {19661, 8000, 20000, 28000, 0, 810, 2, 0, 0, 0, 2, 0},    /* GROWL: every other period: an octave down */
    {13107, 14000, 24000, 27000, 0, 930, 1, 1, 0, 0, 1, 0},  /* FLUTTER: the dog bouncing twice a period */
    {16384, 14000, 9000, 27000, 0, 900, 1, 0, 5, 0, 1, 0},    /* FUZZ: an octave fuzz */
};
static volatile int32_t rattle_fall = 31000;    /* RATTLE: the buzz's fall a block (Q15) */
static volatile uint32_t lfo_inc, lfo_on_now;
static volatile int32_t lfo_depth_q15, lfo_target, lfo_shape;
static volatile int32_t rev_size_q15 = 16000, rev_mix_q15 = 9000;
static volatile int32_t echo_len = 22050, echo_fb_q15, echo_mix_q15;
static volatile int32_t level_q15 = 26000;
static volatile uint32_t fx_bpm = 120;
static volatile uint32_t crank_tpb_q8 = 256;    /* CRANK: turns a beat (Q8): the clock lock needs it */

/* for the screen */
static volatile int32_t melody_pub = -1, chanter2_pub = -1;   /* the melody's pitch now (-1: silent) */
static volatile uint32_t melody_open_pub;       /* 1: the melody sounds open (no key) */
static volatile int32_t wheel_pub;              /* the wheel's speed, Q15 (1.0 = the crank's speed) */
static volatile uint32_t crank_ph_pub;          /* where the crank is in its turn */
static volatile int32_t drive_pub;              /* the wheel's speed with the strokes, Q15 */
static volatile int32_t buzz_pub;               /* the dog, Q15 */
static volatile int32_t drone_lev_pub[ND];
static volatile int32_t out_lev_pub, lim_pub = Q15;
static volatile uint32_t lfo_ph_pub;
static volatile uint32_t coup_mask_pub;         /* RANDOM: this turn's strokes, a bit each 24th */

/* ======================================================================================= the notes (queue) */
enum { EV_OFF, EV_ON, EV_ALL_OFF, EV_KNOCK };
typedef struct { uint8_t type, note; int16_t pitch; } nev_t;   /* pitch Q8 (the scale already in it) */
#define NQ 64u
static nev_t nq[NQ];
static volatile uint32_t nq_w, nq_r;
static void ev_send(uint8_t type, uint8_t note, int32_t pitch)   /* (the main loop) */
{
    if (nq_w - nq_r >= NQ) return;
    nev_t e = {type, note, (int16_t)pitch};
    nq[nq_w % NQ] = e;
    nq_w++;
}
static void note_send(uint8_t on, uint8_t note, int32_t pitch, int32_t vel)   /* (on 2 = all off) */
{
    (void)vel;
    ev_send(on == 2u ? EV_ALL_OFF : on ? EV_ON : EV_OFF, note, pitch);
}

/* ============================================================================================== the voices */
typedef struct {
    uint32_t ph[NSAW];                          /* the phases (FRICTION: ph[1] its step now, ph[2] its noise) */
    int32_t lp1, lp2;
    int32_t pitch;                              /* Q8 */
    int32_t amp;                                /* Q15, as last block left it */
} voice_t;
static voice_t vo[NV];

/* ---- the melody: one voice, the newest key on top of the held ones */
static struct {
    uint8_t gate, note, keyed, pad;
    int32_t target;                             /* the note now (with no key: the open string) */
    int32_t env;                                /* Q15 */
} mel;
static uint8_t stack[16], stack_n;
static int16_t stack_pitch[128];
static int32_t knock_lvl, knock_lp1, knock_lp2;   /* the keys' knock, Q15, falling */
static uint32_t knock_rnd = 0x7F4A7C15u;

static void knock(int32_t amt) { if (amt > knock_lvl) knock_lvl = amt; }

static void melody_go(uint8_t note, int32_t pitch)
{
    mel.target = clampi(pitch, 12 * 256, 116 * 256);
    mel.note = note;
    mel.keyed = 1;
    mel.gate = 1;
}

static void melody_let_go(void)
{
    mel.keyed = 0;
    if (letgo == LG_HOLD) return;
    if (letgo == LG_OPEN) { mel.target = open_pitch; mel.gate = 1; return; }
    mel.gate = 0;
}

static void stack_remove(uint8_t note)
{
    for (uint8_t i = 0; i < stack_n; i++)
        if (stack[i] == note) { for (uint8_t j = i; j + 1u < stack_n; j++) stack[j] = stack[j + 1u]; stack_n--; return; }
}

static void mel_note_on(uint8_t note, int32_t pitch)
{
    note &= 127u;
    stack_remove(note);
    if (stack_n < 16u) stack[stack_n++] = note;
    stack_pitch[note] = (int16_t)pitch;
    melody_go(note, pitch);
    knock(Q15);
}

static void mel_note_off(uint8_t note)
{
    note &= 127u;
    uint8_t was_top = stack_n && stack[stack_n - 1u] == note;
    stack_remove(note);
    if (!was_top) return;
    if (stack_n) { uint8_t n = stack[stack_n - 1u]; melody_go(n, stack_pitch[n]); return; }
    knock(9000);                                /* (the tangent falls back: a softer knock) */
    melody_let_go();
}

static void mel_all_off(void)
{
    stack_n = 0;
    melody_let_go();
}

/* (the ARP and the SEQ call these) */
static void voice_on(uint8_t note, int32_t pitch, int32_t vel) { (void)vel; mel_note_on(note, pitch); }
static void voice_off(uint8_t note) { mel_note_off(note); }

/* ---- the ARP (in the ISR: on the clock's ticks while it runs, else on its own grid at the tempo) */
enum { AP_UP, AP_DOWN, AP_UPDOWN, AP_RANDOM, AP_ORDER, ARP_PATTERNS };
static const char *const arp_pattern_names[ARP_PATTERNS] = {"UP", "DOWN", "UP DOWN", "RANDOM", "AS PLAYED"};
static const uint8_t arp_div[] = {24, 16, 12, 8, 6, 4, 3};      /* ticks of 24 a quarter */
static const char *const arp_rate_names[] = {"1/4", "1/4 T", "1/8", "1/8 T", "1/16", "1/16 T", "1/32"};
#define ARP_RATES (sizeof arp_div)
#define HELD_MAX 16u
static struct { uint8_t note[HELD_MAX]; int16_t pitch[HELD_MAX]; uint8_t n; } held_pub;   /* as played (main loop) */
static volatile uint32_t held_seq;
static volatile uint32_t arp_on, arp_pattern, arp_rate = 4, arp_octaves = 1, arp_gate_q8 = 128;
static uint32_t arp_pos, arp_rnd = 0x2545F491u, arp_grid, arp_last_clk = ~0u, arp_gate_left;
static uint8_t arp_note_on, arp_sounding;
static volatile int32_t arp_step_pub = -1;

static void arp_fire(void)
{
    uint8_t n = held_pub.n;
    if (arp_note_on) { voice_off(arp_sounding); arp_note_on = 0; }
    if (!n) return;
    uint8_t idx[HELD_MAX];                      /* the held notes, low to high (or as played) */
    for (uint8_t i = 0; i < n; i++) idx[i] = i;
    if (arp_pattern != AP_ORDER)
        for (uint8_t i = 1; i < n; i++) { uint8_t t = idx[i]; int8_t j = (int8_t)i - 1;
            while (j >= 0 && held_pub.pitch[idx[j]] > held_pub.pitch[t]) { idx[j + 1] = idx[j]; j--; } idx[j + 1] = t; }
    uint32_t oct = arp_octaves ? arp_octaves : 1u, len = n * oct, i;
    switch (arp_pattern) {
    case AP_DOWN: i = len - 1u - arp_pos % len; break;
    case AP_UPDOWN: { uint32_t per = len > 1u ? 2u * len - 2u : 1u, p = arp_pos % per; i = p < len ? p : per - p; break; }
    case AP_RANDOM: i = rnd_next(&arp_rnd) % len; break;
    default: i = arp_pos % len; break;
    }
    arp_pos++;
    uint8_t k = idx[i % n];
    int32_t pitch = held_pub.pitch[k] + (int32_t)(i / n) * 3072;
    arp_sounding = (uint8_t)clampi(held_pub.note[k] + (int32_t)(i / n) * 12, 0, 127);
    voice_on(arp_sounding, pitch, 0);
    arp_note_on = 1;
    arp_step_pub = (int32_t)i;
}

/* ---- the SEQ: 32 steps, a note each (0 = a rest), played while the transport runs */
#define SEQ_MAX 32u
static struct { uint8_t note[SEQ_MAX]; uint8_t n; } seq;   /* (the main loop writes; the ISR reads) */
static volatile uint32_t seq_rate = 4, seq_gate_q8 = 160;
static volatile int32_t seq_step_pub = -1;
static uint8_t seq_note_on, seq_sounding;
static uint32_t seq_gate_left, seq_last_step = ~0u;
static int32_t seq_pitch_of(uint8_t note);      /* (the scale: dinghy.c) */

static void seq_arp_block(uint32_t n)
{
    uint32_t bpm = fx_bpm ? fx_bpm : 120u;
    uint32_t step_frames = 110250u * arp_div[arp_rate % ARP_RATES] / bpm;   /* 44100 x 60 / 24 / bpm x ticks */
    uint8_t tick = 0;
    if (clk_run) {
        uint32_t t = clk_tick / arp_div[arp_rate % ARP_RATES];
        if (t != arp_last_clk) { arp_last_clk = t; tick = 1; arp_grid = 0; } else arp_grid += n;
    } else {
        arp_last_clk = ~0u;
        arp_grid += n;
        if (arp_grid >= step_frames) { arp_grid -= step_frames; if (arp_grid >= step_frames) arp_grid = 0; tick = 1; }
    }
    static uint8_t had_notes;
    uint8_t notes = held_pub.n != 0 && arp_on;
    if (notes && !had_notes) { arp_pos = 0; arp_fire(); arp_gate_left = step_frames * arp_gate_q8 >> 8; tick = 0; }
    if (!notes && had_notes && arp_note_on) { voice_off(arp_sounding); arp_note_on = 0; arp_step_pub = -1; }
    had_notes = notes;
    if (notes && tick) { arp_fire(); arp_gate_left = step_frames * arp_gate_q8 >> 8; }
    if (arp_note_on) { if (arp_gate_left > n) arp_gate_left -= n; else { voice_off(arp_sounding); arp_note_on = 0; } }

    /* the SEQ */
    if (clk_run && seq.n) {
        uint32_t per = arp_div[seq_rate % ARP_RATES], abs = clk_tick / per, s = abs % seq.n;
        if (abs != seq_last_step) {
            seq_last_step = abs;
            if (seq_note_on) { voice_off(seq_sounding); seq_note_on = 0; }
            seq_step_pub = (int32_t)s;
            if (seq.note[s]) {
                seq_sounding = seq.note[s];
                voice_on(seq_sounding, seq_pitch_of(seq_sounding), 0);
                seq_note_on = 1;
                seq_gate_left = 110250u * per / bpm * seq_gate_q8 >> 8;
            }
        }
        if (seq_note_on) { if (seq_gate_left > n) seq_gate_left -= n; else { voice_off(seq_sounding); seq_note_on = 0; } }
    } else {
        if (seq_note_on) { voice_off(seq_sounding); seq_note_on = 0; }
        seq_step_pub = -1;
        seq_last_step = ~0u;
    }
}

/* ============================================================================================== the LFO */
static uint32_t lfo_ph, lfo_rnd = 0x1234567u;
static int32_t lfo_hold, lfo_prev_half;
static int32_t lfo_value(uint32_t ph)           /* -32767 .. 32767 */
{
    switch (lfo_shape) {
    case LS_TRIANGLE: { int32_t t = (int32_t)(ph >> 16); return t < 32768 ? t * 2 - 32767 : (65535 - t) * 2 - 32767; }
    case LS_SQUARE: return ph < 0x80000000u ? 32767 : -32767;
    case LS_RANDOM:
        if ((int32_t)(ph >> 31) != lfo_prev_half) { lfo_prev_half = (int32_t)(ph >> 31); lfo_hold = (int32_t)rnd_next(&lfo_rnd) - 32768; }
        return lfo_hold;
    default: return sinq(ph);
    }
}

/* ============================================================================================== the crank */
/* How far the wheel runs ahead of the hand's even speed at a point of the turn: each stroke a short bump (a 12th of
 * a turn wide), its height by its accent. Q15 (1.0 = a full stroke). */
static int32_t stroke_at(uint32_t ph, uint32_t pattern, uint32_t mask)
{
    int32_t s = 0;
    uint32_t pos24 = (uint32_t)(((uint64_t)ph * 24u) >> 32), frac = (uint32_t)(((uint64_t)ph * 24u) & 0xFFFFFFFFu);
    for (uint32_t k = 0; k < CP_MAX; k++) {
        uint32_t at, acc;
        if (pattern == CP_RANDOM) {
            if (k >= 6u) break;
            at = k * 4u;
            acc = mask >> at & 1u ? (k == 0u ? 3u : 2u) : 0u;
            if (!acc) continue;
        } else {
            acc = coups_at[pattern][2u * k + 1u];
            if (!acc) break;
            at = coups_at[pattern][2u * k];
        }
        /* the bump: from the stroke's 24th to three 24ths later, a rise and a fall (half a sine) */
        uint32_t d24 = (pos24 + 24u - at) % 24u;
        if (d24 >= 3u) continue;
        uint32_t x = (d24 << 16) + (frac >> 16);          /* 0 .. 196607 over the three 24ths */
        int32_t h = sinq(x * 10923u);                      /* (2^31 / 196608: half a sine, 0 .. 1 .. 0) */
        s += h * (int32_t)acc / 3;
    }
    return s;
}

/* ============================================================================================== the engines
 * A voice's numbers for one block (worked out once a block), then one sample at a time. */
typedef struct {
    uint32_t inc[NSAW];
    uint32_t mod_inc, ratio_q8;
    int32_t a, b, k;                            /* the engine's own */
    int32_t amp0, amp_step;
    uint8_t eng;
} vblock_t;

static void voice_setup(vblock_t *vb, voice_t *v, uint32_t eng, int32_t timbre, int32_t colour, int32_t amp, int32_t drive)
{
    int32_t p = v->pitch;
    uint32_t inc = pitch_inc(p);
    vb->eng = (uint8_t)eng;
    vb->inc[0] = inc;
    timbre = clampi(timbre, 0, Q15);
    colour = clampi(colour, 0, Q15);
    switch (eng) {
    case E_FRICTION: {                          /* PRESSURE: the bow's weight (the corner of the saw, the crunch);
                                                 * GRIT: how unevenly the string catches (rosin), the noise at each slip */
        int32_t press = timbre + ((drive - Q15) >> 2);        /* (a stroke presses harder too) */
        press = clampi(press, 0, Q15);
        vb->k = lpk_at(p + 12 * 256 + (int32_t)(((int64_t)press * 52 * 256) >> 15));
        vb->a = 32768 + press * 3;                            /* (the drive into the crunch: 1 .. 4) */
        vb->b = colour;
        break;
    }
    case E_PHASE: {                             /* DEPTH: how far the sine is bent (the knee); SHAPE: saw -> pulse */
        int32_t knee = 16384 - (int32_t)(((int64_t)timbre * 15800) >> 15);   /* (Q15 of the cycle: 0.5 .. 0.018) */
        vb->a = knee;
        vb->k = (int32_t)(((uint32_t)16384u << 15) / (uint32_t)knee);          /* the slopes: Q15 x 0.5 / knee */
        vb->mod_inc = (uint32_t)(((uint32_t)16384u << 15) / (uint32_t)(32768 - knee));
        vb->b = colour;
        break;
    }
    case E_FORMANT: {                           /* VOWEL: a formant 1 .. 12 times the pitch; NARROW: the window */
        uint32_t r = 256u + (uint32_t)timbre * 11u / 128u;
        uint32_t fhz = pitch_hz_q8(p) * (r >> 4) >> 4;
        if (fhz > 5000u * 256u) r = r * (5000u * 256u) / fhz;
        vb->ratio_q8 = r < 256u ? 256u : r;
        vb->b = colour;
        break;
    }
    case E_SWARM: {                             /* five saws, SPREAD up to +-25 cents; BRIGHT: the low-pass */
        static const int8_t at[NSAW] = {0, -2, 2, -4, 4};
        int32_t spread = timbre * 16 / 32768;
        for (uint32_t i = 1; i < NSAW; i++) vb->inc[i] = pitch_inc(p + at[i] * spread);
        vb->k = lpk_at(p + 6 * 256 + (int32_t)(((int64_t)colour * 60 * 256) >> 15));
        break;
    }
    default: {                                  /* FM: DEPTH 0 .. 4 radians; RATIO the modulator's */
        uint32_t ri = (uint32_t)colour * FM_RATIOS / 32768u;
        vb->mod_inc = (uint32_t)(((uint64_t)inc * fm_ratio_q8[ri % FM_RATIOS]) >> 8);
        vb->a = (int32_t)(((int64_t)timbre * timbre) >> 15);
        break;
    }
    }
    vb->amp0 = v->amp;
    vb->amp_step = (amp - v->amp) / (int32_t)SUB;
    v->amp = amp;
}

static inline int32_t voice_sample(const vblock_t *vb, voice_t *v)
{
    int32_t y;
    switch (vb->eng) {
    case E_FRICTION: {
        /* stick and slip: the string is dragged along (a slow ramp), lets go (the jump back), and is caught again.
         * Each catch comes a little early or late (GRIT), and the slip leaves a breath of noise. */
        if (!v->ph[1]) v->ph[1] = vb->inc[0];
        uint32_t old = v->ph[0];
        v->ph[0] += v->ph[1];
        if (v->ph[0] < old) {                   /* a slip: the next period's length, a little off */
            int32_t j = ((int32_t)rnd_next(&v->ph[2]) - 32768) * (vb->b >> 8) >> 6;   /* (up to +-0.8 %) */
            v->ph[1] = vb->inc[0] + (uint32_t)(int32_t)(((int64_t)(int32_t)(vb->inc[0] >> 8) * j) >> 15);
            v->lp2 = vb->b;                     /* (the slip's noise, falling) */
        }
        int32_t saw = (int32_t)(v->ph[0] >> 16) - 32768;
        int32_t noise = ((int32_t)rnd_next(&v->ph[2]) - 32768) >> 2;
        v->lp2 -= v->lp2 >> 6;
        int32_t x = saw + mul15(noise, v->lp2 + (vb->b >> 4));
        v->lp1 += (int32_t)(((int64_t)(x - v->lp1) * vb->k) >> 16);
        y = softq(mul15(v->lp1, vb->a));
        break;
    }
    case E_PHASE: {
        v->ph[0] += vb->inc[0];
        int32_t f = (int32_t)(v->ph[0] >> 17);  /* 0 .. 32767 over the cycle */
        int32_t knee = vb->a;
        /* the saw: the first half of a cosine squeezed into [0, knee), the rest stretched over [knee, 1) */
        int32_t w = f < knee ? (int32_t)(((int64_t)f * vb->k) >> 15) : 16384 + (int32_t)(((int64_t)(f - knee) * (int32_t)vb->mod_inc) >> 15);
        int32_t saw = -sinq(((uint32_t)w << 17) + 0x40000000u);
        /* the pulse: the same bend twice a cycle, the second half upside down */
        int32_t f2 = (f << 1) & 32767, w2 = f2 < knee ? (int32_t)(((int64_t)f2 * vb->k) >> 15) : 16384 + (int32_t)(((int64_t)(f2 - knee) * (int32_t)vb->mod_inc) >> 15);
        int32_t pul = -sinq(((uint32_t)w2 << 17) + 0x40000000u);
        if (f >= 16384) pul = -pul;
        y = saw + mul15(pul - saw, vb->b);
        break;
    }
    case E_FORMANT: {
        uint32_t old = v->ph[0];
        v->ph[0] += vb->inc[0];
        if (v->ph[0] < old) v->ph[1] = 0;
        else v->ph[1] = (uint32_t)(((uint64_t)v->ph[0] * vb->ratio_q8) >> 8);
        int32_t w = 32767 - (int32_t)(v->ph[0] >> 17);
        int32_t w2 = (w * w) >> 15;
        w += (int32_t)(((int64_t)(((w2 * w2) >> 15) - w) * vb->b) >> 15);
        y = (sinq(v->ph[1]) * w) >> 15;
        y = y * 3 >> 1;
        break;
    }
    case E_SWARM: {
        int32_t s = 0;
        for (uint32_t i = 0; i < NSAW; i++) { v->ph[i] += vb->inc[i]; s += (int32_t)(v->ph[i] >> 16) - 32768; }
        s = s * 2 / 5;
        v->lp1 += (int32_t)(((int64_t)(s - v->lp1) * vb->k) >> 16);
        v->lp2 += (int32_t)(((int64_t)(v->lp1 - v->lp2) * vb->k) >> 16);
        y = v->lp2;
        break;
    }
    default: {
        v->ph[1] += vb->mod_inc;
        v->ph[0] += vb->inc[0];
        int32_t m = sinq(v->ph[1]);
        y = sinq(v->ph[0] + (uint32_t)(((int64_t)m * vb->a * 83443) >> 15));
        break;
    }
    }
    return y;
}

/* ============================================================================================== the space */
#define RV_C 4u
#define RV_A 4u
static const uint16_t rv_comb_len[RV_C] = {3203, 3407, 2957, 3613};
static const uint16_t rv_ap_len[RV_A] = {556, 441, 579, 337};
static int16_t rv_comb[RV_C][4096] POOL;
static int16_t rv_ap[RV_A][1024] POOL;
static uint32_t rv_w;
static int32_t rv_lp[RV_C];
static int16_t echo_buf[ECHO_N] POOL;
static uint32_t echo_w;
static int32_t echo_lp;

static inline int32_t allpass(uint32_t i, int32_t x)
{
    uint32_t L = rv_ap_len[i];
    int32_t d = rv_ap[i][(rv_w - L) & 1023u];
    int32_t v = x + (d >> 1);
    rv_ap[i][rv_w & 1023u] = (int16_t)clampi(v, -32767, 32767);
    return d - (v >> 1);
}

/* ================================================================================================ the block */
static int32_t out_dc[2], lim_env;
static int32_t wheel;                           /* the wheel's speed, Q15 of the crank's */
static uint32_t crank_ph, coup_mask = 0x041u, crank_last_clk = ~0u;
static int32_t buzz;                            /* the dog, Q15 */
static int32_t cotton_y;                        /* the cotton's low-pass */
static int32_t dog_lp, dog_lp2, dog_click, dog_perc, dog_armed = 1;
static uint32_t dog_count;
static uint32_t dog_rnd = 0xD06D06u, coup_rnd = 0xC0FFEEu;
static uint32_t dog_last_ph;

static void rosin_block(int32_t *out, uint32_t frames)
{
    /* ---- the events from the main loop */
    while (nq_r != nq_w) {
        nev_t e = nq[nq_r % NQ];
        nq_r++;
        switch (e.type) {
        case EV_ON: mel_note_on(e.note, e.pitch); break;
        case EV_OFF: mel_note_off(e.note); break;
        default: mel_all_off(); break;
        }
    }

    for (uint32_t b = 0; b < frames; b += SUB) {
        uint32_t n = frames - b < SUB ? frames - b : SUB;
        seq_arp_block(n);
        if (!mel.keyed && !stack_n) {           /* (LET GO or the open string changed while no key is down) */
            if (letgo == LG_OPEN) { mel.target = open_pitch; mel.gate = 1; }
            else if (letgo == LG_STOP) mel.gate = 0;
        }

        /* ---- the LFO */
        lfo_ph += lfo_inc * n;
        lfo_ph_pub = lfo_ph;
        int32_t lfo = lfo_on_now ? mul15(lfo_value(lfo_ph), lfo_depth_q15) : 0;
        int32_t vib = 0, tim = 0, dtrem = Q15, lcrank = 0, ltir = 0, lstroke = 0;
        switch (lfo_target) {
        case LT_VIBRATO: vib = (lfo * 128) >> 15; break;         /* (half a semitone either way: the keys shaken) */
        case LT_TIMBRE: tim = lfo >> 1; break;
        case LT_CRANK: lcrank = lfo >> 2; break;                  /* (the hand faster and slower: up to +-25 %) */
        case LT_TIRANT: ltir = lfo >> 1; break;
        case LT_STROKE: lstroke = lfo; break;                     /* (the wrist harder and softer: +-100 % of STROKE) */
        default: dtrem = clampi(Q15 - ((lfo_depth_q15 - lfo) >> 1), 0, Q15); break;
        }

        /* ---- the crank and the wheel: the hand's speed, the strokes on it, the wheel following (it is heavy) */
        if (crank_on) { wheel += spin_up; if (wheel > Q15) wheel = Q15; }
        else { wheel -= spin_down + (wheel >> 11); if (wheel < 0) wheel = 0; }   /* (it coasts: about a second) */
        uint32_t old_ph = crank_ph;
        int32_t st = stroke_at(crank_ph, coups, coup_mask);
        int32_t stroke = clampi(stroke_q15 + lstroke, 0, Q15);
        int32_t jump = mul15(st, stroke * 9 / 10 * 2);          /* (STROKE: the wheel up to +180 %) */
        if (crank_push && crank_on) jump = 58982;              /* (SEL held: the wrist pushes as hard as it can) */
        int32_t hand = Q15 + (sinq(crank_ph) >> 5) + lcrank;    /* (a hand is never quite even: 3 % each turn) */
        int32_t drive = mul15(wheel, hand + jump);
        drive = clampi(drive, 0, 3 * Q15);
        crank_ph += (uint32_t)(((uint64_t)crank_inc * (uint32_t)clampi(mul15(wheel, hand), 0, 2 * Q15) * n) >> 15);
        if (clk_run && crank_on && wheel > 30000) {   /* (the transport runs: the turns stay on its beats) */
            uint32_t t = clk_tick;
            if (t != crank_last_clk) {
                crank_last_clk = t;
                uint32_t r = (t % 6144u) * crank_tpb_q8 % 6144u;       /* (turns since the start, the fraction: 24 x 256) */
                uint32_t want = r * 699051u;                          /* (2^32 / 6144) */
                int32_t err = (int32_t)(want - crank_ph);
                crank_ph += (uint32_t)(err >> 3);
            }
        } else crank_last_clk = ~0u;
        if (crank_ph < old_ph && coups == CP_RANDOM) {   /* RANDOM: a new turn, new strokes (the first always) */
            uint32_t r = rnd_next(&coup_rnd);
            coup_mask = 1u | ((r & 1u) << 4) | ((r >> 1 & 1u) << 8) | ((r >> 2 & 1u) << 12) | ((r >> 3 & 1u) << 16) | ((r >> 4 & 1u) << 20);
        }
        crank_ph_pub = crank_ph;
        coup_mask_pub = coup_mask;
        wheel_pub = wheel;
        drive_pub = drive;

        /* the strings speak when the wheel rubs fast enough; louder and brighter the faster */
        int32_t grip = clampi((drive - 5000) * 2, 0, Q15);
        grip = mul15(grip, grip);
        int32_t speak = clampi(grip + ((drive - Q15) >> 3), 0, Q15 + 6000);

        /* the dog: up when the wheel runs faster than the TIRANT allows; it falls back by RATTLE */
        int32_t thr = tirant_q15 + ltir;
        int32_t over = drive - thr;
        int32_t want = over > 0 ? clampi(over * 8, 0, Q15) : 0;   /* (fully up a little past the line) */
        const buzz_t *bz = &buzz_styles[buzz_style % BUZZES];
        if (want > buzz) buzz += (want - buzz) >> bz->rise;
        else buzz = mul15(buzz, rattle_fall);
        if (bz->perc) {                         /* (PERCUSSIVE: one short tick as a stroke begins, whatever the RATTLE;
                                                 * the next only once the stroke is over) */
            uint8_t in_stroke = st > 0 || crank_push || coups == CP_OFF;
            if (dog_armed && want > 8000 && in_stroke) { dog_perc = Q15; dog_click = Q15; dog_armed = 0; }
            if (want < 2000 || !in_stroke || crank_ph < old_ph) dog_armed = 1;   /* (between strokes; a loose dog with
                                                                                  * no strokes: a tick each turn) */
            dog_perc = mul15(dog_perc, 31430);  /* (about 40 ms to -40 dB) */
            if (buzz > dog_perc) buzz = dog_perc;
        }
        if (!crank_on && wheel < 8000) buzz = mul15(buzz, 20000);
        buzz_pub = buzz;

        /* ---- the melody: its envelope (the wheel's grip on it), its pitch */
        if (mel.gate) { mel.env += atk_step; if (mel.env > Q15) mel.env = Q15; }
        else { mel.env -= rel_step; if (mel.env < 0) mel.env = 0; }
        vo[0].pitch = mel.target + vib;
        int32_t c2 = chanter2 != CH_ONE ? mel.target + chanter_q8[chanter2 % CHANTERS] : -1;
        if (c2 >= 0) vo[1].pitch = clampi(c2, 12 * 256, 120 * 256) + vib;
        int32_t mamp = mul15(mul15(mel.env, speak), melody_lvl);
        melody_pub = mamp > 300 ? mel.target : -1;
        chanter2_pub = mamp > 300 && c2 >= 0 ? c2 : -1;
        melody_open_pub = !mel.keyed && letgo == LG_OPEN;

        /* ---- the drones: each on the wheel or not */
        int32_t damp[ND];
        for (uint32_t i = 0; i < ND; i++) {
            voice_t *v = &vo[2 + i];
            int32_t t = drone_target[i];
            if (t >= 0) {
                if (!v->amp) v->pitch = t;
                else { int32_t d = t - v->pitch; v->pitch += clampi(d, -6, 6); }   /* (a retuned peg: it slides) */
            }
            int32_t a = t >= 0 ? mul15(mul15(speak, drone_lvl[i]), dtrem) : 0;
            if (i == DR_TROMP) a = mul15(a, Q15 - (buzz >> 1));   /* (the dog up: the string's own tone gives way) */
            damp[i] = (a * 2) / 5;
            drone_lev_pub[i] = a;
        }

        /* ---- each voice's numbers for this block */
        vblock_t vb[NV];
        voice_setup(&vb[0], &vo[0], part_eng[0], part_timbre[0] + tim, part_colour[0], mamp, drive);
        voice_setup(&vb[1], &vo[1], part_eng[0], part_timbre[0] + tim - 1500, part_colour[0],
                    c2 >= 0 ? mul15(mamp, chanter2_lvl) : 0, drive);
        for (uint32_t i = 0; i < ND; i++)
            voice_setup(&vb[2 + i], &vo[2 + i], part_eng[1], part_timbre[1] + tim + (int32_t)i * 700, part_colour[1], damp[i], drive);
        uint8_t live[NV];
        for (uint32_t i = 0; i < NV; i++) live[i] = vb[i].amp0 != 0 || vo[i].amp != 0;

        /* the dog's sound: the trompette's own period, slapped */
        uint32_t tinc = vb[2 + DR_TROMP].inc[0];
        int32_t blvl = drone_target[DR_TROMP] >= 0 ? mul15(mul15(buzz, drone_lvl[DR_TROMP]), speak) : 0;
        uint32_t duty = (uint32_t)bz->duty << 16;
        int32_t dlk = clampi(bz->bright + (buzz >> 3), 0, 31000);   /* (its brightness, Q15: the harder up, the brighter) */
        int32_t click_fall = bz->crack_fall, crack_amt = bz->crack, rasp = bz->rasp, bgain = bz->gain;
        uint32_t ddiv = bz->div ? bz->div : 1u;

        int32_t rsize = rev_size_q15, rmix = rev_mix_q15;
        int32_t rfb = 22938 + (int32_t)(((int64_t)rsize * 8520) >> 15);
        int32_t rdamp = 9000 + (int32_t)(((int64_t)(Q15 - rsize) * 12000) >> 15);
        uint32_t rlen[RV_C];
        for (uint32_t c = 0; c < RV_C; c++) rlen[c] = 900u + (uint32_t)(((uint64_t)(rv_comb_len[c] - 900u) * (uint32_t)rsize) >> 15);
        uint32_t elen = (uint32_t)clampi(echo_len, 64, (int32_t)ECHO_N - 4);
        int32_t efb = echo_fb_q15, emix = echo_mix_q15, lvl = level_q15, ck = cotton_k;
        int32_t kl = knock_lvl, kv = keys_lvl;

        for (uint32_t s = 0; s < n; s++) {
            int32_t sum = 0;
            for (uint32_t i = 0; i < NV; i++) {
                if (!live[i]) continue;
                int32_t a = vb[i].amp0 + vb[i].amp_step * (int32_t)s;
                sum += mul15(voice_sample(&vb[i], &vo[i]), a);
            }
            /* COTTON: the strings through a low-pass */
            cotton_y += (int32_t)(((int64_t)(sum - cotton_y) * ck) >> 16);
            sum = cotton_y;
            /* the dog: a slap of the bridge each period of the trompette (a narrow pulse and a crack of wood) */
            if (blvl > 0) {
                uint32_t prev = dog_last_ph;
                dog_last_ph += tinc;
                int32_t nz = (int32_t)rnd_next(&dog_rnd) - 32768;
                if (dog_last_ph < prev) {       /* a new period of the trompette */
                    dog_count++;
                    if (dog_count % ddiv == 0u) dog_click = Q15;
                    if (rasp) dog_last_ph += (uint32_t)(nz * (rasp >> 3));   /* (GRITTY: the slap early or late) */
                }
                if (bz->flutter && prev < 0x80000000u && dog_last_ph >= 0x80000000u) dog_click = 16000;
                /* the pulse, over DIV periods: the bridge is up for the first DUTY of them */
                uint32_t ph = ddiv > 1u ? (dog_count & 1u) << 31 | dog_last_ph >> 1 : dog_last_ph;   /* (DIV 2: over two periods) */
                int32_t pulse = ph < duty ? 26000 : -26000;
                if (bz->flutter && ph >= 0x80000000u && ph - 0x80000000u < duty / 2u) pulse = 16000;   /* (the bounce) */
                if (bz->fuzz) {                 /* (FUZZ: a triangle folded up an octave, the slaps on top of it) */
                    int32_t tri = (int32_t)(ph >> 16) - 32768;
                    tri = (tri < 0 ? -tri : tri) * 2 - 32768;
                    pulse = (pulse >> 3) + tri;
                }
                int32_t x = pulse + mul15(mul15(nz, dog_click), crack_amt) + mul15(nz, rasp);
                dog_click = mul15(dog_click, click_fall);
                dog_lp += mul15(x - dog_lp, dlk);
                int32_t y = dog_lp;
                if (bz->nasal) { dog_lp2 += mul15(dog_lp - dog_lp2, 2500); y = (dog_lp - dog_lp2) * 3 / 2; }
                if (bz->fuzz) y = softq(y * bz->fuzz) * 4 / 5;
                sum += mul15(y, blvl) * bgain >> 9;   /* (a dog cuts through: it needs no help) */
            } else { dog_lp -= dog_lp >> 6; dog_lp2 -= dog_lp2 >> 6; }
            /* the keys' knock: a short burst of noise, filtered to a wooden tock */
            if (kl > 8) {
                int32_t nz = (int32_t)rnd_next(&knock_rnd) - 32768;
                knock_lp1 += (nz - knock_lp1) >> 1;
                knock_lp2 += (knock_lp1 - knock_lp2) >> 3;
                sum += mul15(knock_lp1 - knock_lp2, mul15(kl, kv)) * 2;
                kl = mul15(kl, 31400);          /* (gone in ~5 ms) */
            } else kl = 0;
            int32_t dry = (sum * 5) >> 5;
            /* the reverb */
            int32_t rin = dry >> 2, racc = 0;
            for (uint32_t c = 0; c < RV_C; c++) {
                int32_t d = rv_comb[c][(rv_w - rlen[c]) & 4095u];
                rv_lp[c] += (int32_t)(((int64_t)(d - rv_lp[c]) * (Q15 - rdamp)) >> 15);
                rv_comb[c][rv_w & 4095u] = (int16_t)clampi(rin + mul15(rv_lp[c], rfb), -32767, 32767);
                racc += d;
            }
            racc >>= 1;
            int32_t rl = allpass(1, allpass(0, racc)), rr = allpass(3, allpass(2, racc));
            rv_w++;
            /* the echo */
            int32_t e = echo_buf[(echo_w - elen) & (ECHO_N - 1u)] * 2;
            echo_lp += (e - echo_lp) >> 2;
            e = echo_lp;
            echo_buf[echo_w & (ECHO_N - 1u)] = (int16_t)(softq(dry + mul15(e, efb)) >> 1);
            echo_w++;
            int32_t o[2];
            int32_t wet_e = mul15(e, emix);
            o[0] = dry + mul15(rl, rmix) * 2 + wet_e;
            o[1] = dry + mul15(rr, rmix) * 2 + wet_e;
            int32_t pk = 0;
            for (uint32_t c = 0; c < 2u; c++) {
                o[c] = mul15(o[c], lvl);
                out_dc[c] += o[c] - (out_dc[c] >> 9);
                o[c] -= out_dc[c] >> 9;
                int32_t a = o[c] < 0 ? -o[c] : o[c];
                if (a > pk) pk = a;
            }
            if (pk > lim_env) lim_env += (pk - lim_env) >> 1; else lim_env -= lim_env >> 12;
            int32_t lg = lim_env > 12000 ? (int32_t)(393216000u / (uint32_t)lim_env) : Q15;
            for (uint32_t c = 0; c < 2u; c++) {
                int32_t v = mul15(o[c], lg);
                out[2u * (b + s) + c] += mul15(softq(v * 2), 16000);
            }
        }
        knock_lvl = kl;
        /* ---- once in a while: the levels */
        static uint32_t win;
        win += n;
        if (win >= 2048u) {
            win = 0;
            out_lev_pub = lim_env;
            lim_pub = lim_env > 12000 ? (int32_t)(393216000u / (uint32_t)lim_env) : Q15;
        }
    }
}
