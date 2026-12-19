/* Flappy Bird — Enhanced Edition for Game Boy Advance
 *
 * Features:
 *   - Classic flap physics, pipes with progressive difficulty
 *   - Collectible coins (attached to pipe gaps) for bonus score & revival
 *   - Revival system: press B on game over, spend 3 coins to revive (max 3/run)
 *   - Polished sky / clouds / hills / scrolling ground, animated mascot & logo
 *   - HUD with score, best, coins, revives left, NEW BEST banner
 *   - Pause screen (START), rank system, lifetime coin counter
 *   - SRAM high-score / total-coin persistence (works on emulators & flashcarts)
 *   - PSG sound effects + multi-note jingles for coins, revive, new best, death
 *
 * Video: mode 4 (240x160, 8bpp paletted), double-buffered via page flip
 * Minimal GBA hardware type and register definitions are included in this file.
 *
 * Made by Hemant Bhattarai
 * GitHub: https://github.com/hemantabhattarai5i
 *
 */

/* Minimal GBA type and hardware definitions, inlined for this source-only release. */
typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long long u64;
typedef signed char        s8;
typedef signed short       s16;
typedef signed int         s32;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;

/* display */
#define REG_DISPCNT     (*(vu32*)0x04000000)
#define REG_DISPSTAT    (*(vu16*)0x04000004)
#define REG_VCOUNT      (*(vu16*)0x04000006)
#define REG_KEYINPUT    (*(vu16*)0x04000130)

/* sound (PSG channels) */
#define REG_SOUND1CNT_L (*(vu16*)0x04000060)
#define REG_SOUND1CNT_H (*(vu16*)0x04000062)
#define REG_SOUND1CNT_X (*(vu16*)0x04000064)
#define REG_SOUND2CNT_L (*(vu16*)0x04000068)
#define REG_SOUND2CNT_H (*(vu16*)0x0400006A)
#define REG_SOUND2CNT_X (*(vu16*)0x0400006C)
#define REG_SOUND3CNT_L (*(vu16*)0x04000070)
#define REG_SOUND3CNT_H (*(vu16*)0x04000072)
#define REG_SOUND3CNT_X (*(vu16*)0x04000074)
#define REG_SOUND4CNT_L (*(vu16*)0x04000078)
#define REG_SOUND4CNT_H (*(vu16*)0x0400007C)
#define REG_SOUNDCNT_L  (*(vu16*)0x04000080)
#define REG_SOUNDCNT_H  (*(vu16*)0x04000082)
#define REG_SOUNDCNT_X  (*(vu16*)0x04000084)

#define BG_PALETTE      ((vu16*)0x05000000)
#define OBJ_PALETTE     ((vu16*)0x05000200)

/* key bits in REG_KEYINPUT (active low) */
#define KEY_A       0x0001
#define KEY_B       0x0002
#define KEY_SELECT  0x0004
#define KEY_START   0x0008
#define KEY_RIGHT   0x0010
#define KEY_LEFT    0x0020
#define KEY_UP      0x0040
#define KEY_DOWN    0x0080
#define KEY_R       0x0100
#define KEY_L       0x0200

/* ------------------------------------------------------------------ */
/* video                                                               */
/* ------------------------------------------------------------------ */

#define PAGE_A ((u16*)0x06000000)
#define PAGE_B ((u16*)0x0600A000)

#define RGB15(r, g, b) ((u16)((r) | ((g) << 5) | ((b) << 10)))

enum {
    C_SKY, C_SKY_TOP, C_SKY_LOW, C_CLOUD, C_CLOUD_SH,
    C_HILL_FAR, C_HILL_NEAR,
    C_GRASS, C_GRASS_D, C_DIRT, C_DIRT_D, C_DIRT_L,
    C_PIPE, C_PIPE_D, C_PIPE_L,
    C_YEL, C_YEL_D, C_WHT, C_BLK, C_ORG,
    C_PANEL, C_PANEL_L, C_COIN, C_COIN_D, C_RED, C_RED_D,
    C_GRAY, C_MINT, C_SUN, C_NAVY,
    C_COUNT
};

static const u16 PAL_DATA[C_COUNT] = {
    RGB15(14, 24, 25),   /* C_SKY     #70C5CE */
    RGB15(9,  21, 28),   /* C_SKY_TOP deeper blue */
    RGB15(20, 29, 28),   /* C_SKY_LOW warm horizon */
    RGB15(31, 31, 31),   /* C_CLOUD */
    RGB15(25, 30, 31),   /* C_CLOUD_SH */
    RGB15(10, 23, 20),   /* C_HILL_FAR */
    RGB15(7,  19, 13),   /* C_HILL_NEAR */
    RGB15(15, 29, 9),    /* C_GRASS */
    RGB15(9,  20, 6),    /* C_GRASS_D */
    RGB15(27, 26, 16),   /* C_DIRT */
    RGB15(21, 19, 10),   /* C_DIRT_D */
    RGB15(30, 29, 21),   /* C_DIRT_L */
    RGB15(14, 23, 5),    /* C_PIPE */
    RGB15(9,  17, 4),    /* C_PIPE_D */
    RGB15(20, 28, 9),    /* C_PIPE_L */
    RGB15(31, 28, 4),    /* C_YEL */
    RGB15(28, 20, 2),    /* C_YEL_D */
    RGB15(31, 31, 31),   /* C_WHT */
    RGB15(3,  3,  5),    /* C_BLK */
    RGB15(31, 14, 6),    /* C_ORG */
    RGB15(5,  8,  18),   /* C_PANEL */
    RGB15(17, 26, 40),   /* C_PANEL_L */
    RGB15(31, 26, 5),    /* C_COIN */
    RGB15(24, 15, 2),    /* C_COIN_D */
    RGB15(31, 7,  6),    /* C_RED */
    RGB15(20, 4,  4),    /* C_RED_D */
    RGB15(18, 20, 22),   /* C_GRAY */
    RGB15(20, 31, 23),   /* C_MINT */
    RGB15(31, 30, 14),   /* C_SUN */
    RGB15(6,  10, 24),   /* C_NAVY */
};

static int g_page;   /* page currently displayed: 0 = PAGE_A, 1 = PAGE_B */

static u16 *back(void) { return g_page ? PAGE_A : PAGE_B; }

static void flip(void)
{
    g_page ^= 1;
    if (g_page) REG_DISPCNT |= 0x10u; else REG_DISPCNT &= ~0x10u;
}

static void clear_page(u16 *buf, u8 idx)
{
    u32 v = idx | ((u32)idx << 8);
    v |= v << 16;
    u32 *p = (u32*)buf;
    for (int i = 0; i < 240 * 160 / 4; i++) p[i] = v;
}

/* filled rectangle; 16-bit writes over even pixel pairs; clipped */
static void rect(int x, int y, int w, int h, u8 idx)
{
    if (w <= 0 || h <= 0) return;
    x &= ~1; w &= ~1;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 240) w = 240 - x;
    if (y + h > 160) h = 160 - y;
    if (w <= 0 || h <= 0) return;
    u16 c = idx | ((u16)idx << 8);
    u16 *p = back() + (u32)y * 120 + (u32)(x >> 1);
    for (int r = 0; r < h; r++) {
        for (int i = 0; i < (w >> 1); i++) p[i] = c;
        p += 120;
    }
}

/* single pixel write (read-modify-write on the 16-bit VRAM pair) */
static inline void pset(int x, int y, u8 idx)
{
    if ((unsigned)x >= 240u || (unsigned)y >= 160u) return;
    u16 *p = back() + (u32)y * 120 + (u32)(x >> 1);
    u16 v = *p;
    if (x & 1) v = (u16)((v & 0x00FFu) | ((u16)idx << 8));
    else       v = (u16)((v & 0xFF00u) | idx);
    *p = v;
}

/* ------------------------------------------------------------------ */
/* 3x5 pixel font                                                      */
/* ------------------------------------------------------------------ */

static const u16 FONT_NUM[10] = {
    0b111101101101111, /* 0 */
    0b010110010010111, /* 1 */
    0b111001111100111, /* 2 */
    0b111001111001111, /* 3 */
    0b101101111001001, /* 4 */
    0b111100111001111, /* 5 */
    0b111100111101111, /* 6 */
    0b111001010010010, /* 7 */
    0b111101111101111, /* 8 */
    0b111101111001111, /* 9 */
};

static const u16 FONT_ALPHA[26] = {
    0b010101111101101, /* A */
    0b110101110101110, /* B */
    0b011100100100011, /* C */
    0b110101101101110, /* D */
    0b111100110100111, /* E */
    0b111100110100100, /* F */
    0b011100101101011, /* G */
    0b101101111101101, /* H */
    0b111010010010111, /* I */
    0b011001001101010, /* J */
    0b101101110101101, /* K */
    0b100100100100111, /* L */
    0b101111111101101, /* M */
    0b110101101101101, /* N */
    0b010101101101010, /* O */
    0b110101110100100, /* P */
    0b010101101010001, /* Q */
    0b110101110110101, /* R */
    0b011100010001110, /* S */
    0b111010010010010, /* T */
    0b101101101101111, /* U */
    0b101101101101010, /* V */
    0b101101111111101, /* W */
    0b101101010101101, /* X */
    0b101101010010010, /* Y */
    0b111001010100111, /* Z */
};

static u16 glyph(char c)
{
    if (c >= 'a' && c <= 'z') c = (char)(c - 32);
    if (c >= '0' && c <= '9') return FONT_NUM[c - '0'];
    if (c >= 'A' && c <= 'Z') return FONT_ALPHA[c - 'A'];
    switch (c) {
    case ' ': return 0;
    case '!': return 0b010010010000010;
    case '-': return 0b000000111000000;
    case '.': return 0b000000000000010;
    case ':': return 0b000010000010000;
    case '/': return 0b001001010100100;
    case '+': return 0b000010111010000;
    case '=': return 0b000111000111000;
    case '?': return 0b110001010000010;
    case '<': return 0b001010100010001;
    case '>': return 0b100010001010100;
    case '[': return 0b110100100100110;
    case ']': return 0b011001001001011;
    case '\'': return 0b010010000000000;
    }
    return 0;
}

static int text_w(const char *s, int scale)
{
    int n = 0;
    while (s[n]) n++;
    return n ? (n * 4 - 1) * scale : 0;
}

/* 1x renderer: per-pixel writes (crisp small text) */
static void text_px(int x, int y, u8 col, const char *s)
{
    while (*s) {
        u16 g = glyph(*s);
        if (g) {
            for (int r = 0; r < 5; r++)
                for (int c = 0; c < 3; c++)
                    if (g & (1 << (14 - (r * 3 + c))))
                        pset(x + c, y + r, col);
        }
        x += 4;
        s++;
    }
}

/* even scale (2, 4, ...) renderer: fast rectangle fills, x must be even.
 * scale 1 is routed to the per-pixel renderer so it stays usable. */
static void text(int x, int y, int scale, u8 idx, const char *s)
{
    if (scale == 1) { text_px(x, y, idx, s); return; }
    x &= ~1;
    while (*s) {
        if (*s != ' ') {
            u16 g = glyph(*s);
            for (int r = 0; r < 5; r++)
                for (int c = 0; c < 3; c++)
                    if (g & (1 << (14 - (r * 3 + c))))
                        rect(x + c * scale, y + r * scale, scale, scale, idx);
        }
        x += 4 * scale;
        s++;
    }
}

/* text with drop shadow */
static void text_sh(int x, int y, int scale, u8 col, u8 shadow, const char *s)
{
    int d = (scale >= 2) ? 2 : 1;
    if (scale >= 2) x &= ~1;
    text(x + d, y + d, scale, shadow, s);
    text(x, y, scale, col, s);
}

static void text_sh_c(int y, int scale, u8 col, u8 shadow, const char *s)
{
    int x = (240 - text_w(s, scale)) >> 1;
    text_sh(x, y, scale, col, shadow, s);
}

/* outlined display text with shadow */
static void text_big(int x, int y, int scale, u8 fill, u8 outline, u8 shadow, const char *s)
{
    int d = (scale >= 2) ? 2 : 1;
    if (scale >= 2) x &= ~1;
    if (shadow != 255) text(x + d, y + d, scale, shadow, s);
    text(x - d, y, scale, outline, s);
    text(x + d, y, scale, outline, s);
    text(x, y - d, scale, outline, s);
    text(x, y + d, scale, outline, s);
    text(x, y, scale, fill, s);
}

static void text_big_c(int y, int scale, u8 fill, u8 outline, u8 shadow, const char *s)
{
    int x = (240 - text_w(s, scale)) >> 1;
    if (scale >= 2) x &= ~1;
    text_big(x, y, scale, fill, outline, shadow, s);
}

/* ------------------------------------------------------------------ */
/* numbers / strings (no libc)                                         */
/* ------------------------------------------------------------------ */

static char *app_str(char *p, const char *s)
{
    while (*s) *p++ = *s++;
    return p;
}

static char *app_num(char *p, int val)
{
    char t[10];
    int n = 0;
    u32 v = (u32)val;
    do { t[n++] = (char)('0' + (v % 10u)); v /= 10u; } while (v);
    while (n) *p++ = t[--n];
    return p;
}

/* right-aligned number; x_right = x just past the right edge */
static void num_right(int x_right, int y, int scale, u8 col, int val)
{
    char b[12];
    char *p = app_num(b, val);
    *p = 0;
    int x = x_right - text_w(b, scale);
    if (scale >= 2) x &= ~1;
    text(x, y, scale, col, b);
}

/* ------------------------------------------------------------------ */
/* sprites                                                             */
/* ------------------------------------------------------------------ */

static u8 char_col(char c)
{
    switch (c) {
    case 'K': return C_BLK;
    case 'Y': return C_YEL;
    case 'W': return C_WHT;
    case 'O': return C_ORG;
    case 'G': return C_COIN;
    case 'D': return C_COIN_D;
    case 'R': return C_RED;
    case 'r': return C_RED_D;
    case 'M': return C_MINT;
    case 'S': return C_SUN;
    case 'P': return C_PANEL_L;
    case 'N': return C_NAVY;
    case 'A': return C_GRAY;
    case 'T': return C_DIRT_L;
    }
    return C_BLK;
}

/* character-map sprite blitter, '.' = transparent, arbitrary x/y */
static void draw_sprite(int x, int y, const char *const *map, int w, int h)
{
    for (int r = 0; r < h; r++) {
        int yy = y + r;
        if (yy < 0 || yy >= 160) continue;
        const char *row = map[r];
        for (int c = 0; c < w; c++) {
            char ch = row[c];
            if (ch == '.' || ch == 0) continue;
            int xx = x + c;
            if (xx < 0 || xx >= 240) continue;
            pset(xx, yy, char_col(ch));
        }
    }
}

/* bird sprite (12x10 character map, '.' = keep background) */
static const char *const BIRD_MAP[10] = {
    "....KKKKKK..",
    "..KKYYYYWWK.",
    ".KYYYYYWWWK.",
    ".KYYYYYWKWK.",
    "KYYYYYYYYYKK",
    "KYYYYYYYYOOO",
    "KYYYYYYYKKK.",
    ".KYYYYYYYYK.",
    "..KYYYYYYK..",
    "...KKKKKK...",
};

/* wing_dy 3 = wing raised, 5 = wing lowered; scale 1 or 2 (even) */
static void draw_bird(int px, int py, int scale, int wing_dy)
{
    if (scale == 1) {
        for (int r = 0; r < 10; r++)
            for (int c = 0; c < 12; c++) {
                char ch = BIRD_MAP[r][c];
                if (ch != '.') pset(px + c, py + r, char_col(ch));
            }
    } else {
        px &= ~1;
        for (int r = 0; r < 10; r++)
            for (int c = 0; c < 12; c++) {
                char ch = BIRD_MAP[r][c];
                if (ch != '.')
                    rect(px + c * scale, py + r * scale, scale, scale, char_col(ch));
            }
    }
    int ww = 4 * scale;
    rect(px, py + wing_dy * scale, ww, 2 * scale, C_BLK);
    rect(px, py + (wing_dy + 2) * scale, ww, 3 * scale, C_YEL_D);
    rect(px, py + (wing_dy + 5) * scale, ww, scale, C_BLK);
}

/* spinning coin, two frames (10x10 / 6x10) */
static const char *const COIN_A[10] = {
    "...DDDD...",
    "..DYYYYD..",
    ".DYWWYYYD.",
    "DYWYYYYYOD",
    "DYWYYYYYOD",
    "DYWYYYYYOD",
    "DYWYYYYYOD",
    ".DYYYYYOD.",
    "..DYYYOD..",
    "...DDDD...",
};

static const char *const COIN_B[10] = {
    "..DD..",
    ".DYYD.",
    "DYWYYD",
    "DYWYOD",
    "DYWYOD",
    "DYWYOD",
    "DYWYOD",
    "DYWYOD",
    ".DYYD.",
    "..DD..",
};

static void draw_coin(int x, int y, int anim)
{
    if (anim & 1) draw_sprite(x + 2, y, COIN_B, 6, 10);
    else          draw_sprite(x, y, COIN_A, 10, 10);
}

/* ------------------------------------------------------------------ */
/* random                                                              */
/* ------------------------------------------------------------------ */

static u32 g_seed = 0x1234ABCDu;

static u32 rng_next(void)
{
    g_seed = g_seed * 1664525u + 1013904223u;
    return g_seed;
}

/* ------------------------------------------------------------------ */
/* sound (PSG)                                                         */
/* ------------------------------------------------------------------ */

#define N_C4  1547
#define N_D4  1602
#define N_E4  1650
#define N_F4  1673
#define N_G4  1714
#define N_A4  1750
#define N_B4  1777
#define N_C5  1798
#define N_D5  1825
#define N_E5  1849
#define N_F5  1860
#define N_G5  1881
#define N_A5  1899
#define N_B5  1915
#define N_C6  1923
#define N_D6  1936
#define N_E6  1949
#define N_F6  1959
#define N_G6  1964
#define N_A6  1972
#define N_B6  1982
#define N_C7  1985

static void snd_init(void)
{
    REG_SOUNDCNT_X = 0x80;    /* master on */
    REG_SOUNDCNT_L = 0xFF77;  /* all PSG ch on L+R, max volume */
    REG_SOUNDCNT_H = 0x0002;  /* PSG 100% */
}

static void tone_ch1(u16 period, u8 vol)
{
    REG_SOUND1CNT_L = 0;
    REG_SOUND1CNT_H = (u16)((vol << 12) | (1u << 8) | (2u << 6));
    REG_SOUND1CNT_X = (u16)(0x8000u | period);
}

static void tone_ch2(u16 period, u8 vol)
{
    REG_SOUND2CNT_L = (u16)((vol << 12) | (1u << 8) | (2u << 6));
    REG_SOUND2CNT_X = (u16)(0x8000u | period);
}

static void snd_flap(void)   { tone_ch1(1783, 9); }
static void snd_score(void)  { tone_ch2(1923, 10); }
static void snd_deny(void)   { tone_ch2(1500, 7); }

static void snd_hit(void)
{
    REG_SOUND4CNT_L = (14u << 12) | (4u << 8);
    REG_SOUND4CNT_H = 0x8000u | 5;
}

/* tiny jingle sequencer on channel 2 (4 frames per note, 0 = rest) */
static const u16 J_COIN[]    = { N_C6, N_E6, N_G6 };
static const u16 J_NEWBEST[] = { N_C6, N_E6, N_G6, N_C7 };
static const u16 J_REVIVE[]  = { N_G4, N_C5, N_E5, N_G5, N_C6, N_E6 };
static const u16 J_DIE[]     = { N_A4, N_F4, N_D4, 0, N_D4 };
static const u16 J_START[]   = { N_C5, N_E5, N_G5 };

static const u16 *g_jingle;
static u8 g_jingle_len, g_jingle_pos, g_jingle_t;

static void jingle_play(const u16 *notes, u8 len)
{
    g_jingle = notes;
    g_jingle_len = len;
    g_jingle_pos = 0;
    g_jingle_t = 0;
}

static void update_sfx(void)
{
    if (!g_jingle) return;
    if (g_jingle_t == 0) {
        u16 p = g_jingle[g_jingle_pos++];
        if (p) tone_ch2(p, 13);
        else   REG_SOUND2CNT_L = 0;
        g_jingle_t = 4;
        if (g_jingle_pos >= g_jingle_len) g_jingle = 0;
    } else {
        g_jingle_t--;
    }
}

/* ------------------------------------------------------------------ */
/* persistent save (SRAM at 0x0E000000)                                */
/* ------------------------------------------------------------------ */

#define SRAM ((volatile u8*)0x0E000000)

static int g_best, g_total_coins;      /* loaded from SRAM at boot */

static void load_save(void)
{
    volatile u8 *s = SRAM;
    u8 c = 0x5A;
    for (int i = 0; i < 8; i++) c ^= s[i];
    if (s[0] == 'F' && s[1] == 'L' && s[2] == 'A' && s[3] == 'P' && s[8] == c) {
        g_best = s[4] | (s[5] << 8);
        g_total_coins = s[6] | (s[7] << 8);
    }
}

static void save_game(void)
{
    volatile u8 *s = SRAM;
    s[0] = 'F'; s[1] = 'L'; s[2] = 'A'; s[3] = 'P';
    s[4] = (u8)(g_best & 0xFF);
    s[5] = (u8)((g_best >> 8) & 0xFF);
    s[6] = (u8)(g_total_coins & 0xFF);
    s[7] = (u8)((g_total_coins >> 8) & 0xFF);
    u8 c = 0x5A;
    for (int i = 0; i < 8; i++) c ^= s[i];
    s[8] = c;
}

/* ------------------------------------------------------------------ */
/* game state                                                          */
/* ------------------------------------------------------------------ */

enum { ST_TITLE, ST_READY, ST_PLAY, ST_PAUSE, ST_OVER };

#define BIRD_X        40
#define GRAV          56       /* 8.8 fixed point: ~0.22 px/frame^2 */
#define FLAP_V        (-660)   /* ~2.6 px/frame upward */
#define MAXFALL       1300     /* ~5.1 px/frame */
#define PIPE_SPACING  116      /* px between pipe pairs */
#define PIPE_W        24
#define LIP_H         6
#define MAXPIPES      4
#define REVIVE_COST   3
#define MAX_REVIVES   3
#define MAX_PART      28
#define GROUND_Y      140

static int  g_state;
static u32  g_frame;
static u16  g_keys_prev, g_pressed;
static u32  g_scroll;              /* world scroll accumulator for parallax */
static int  g_score, g_best_at_start;
static int  g_coins;               /* coins collected this run */
static int  g_revives_used;
static int  g_new_best, g_newbest_t;
static s32  g_by;                  /* bird y, 8.5 fixed */
static s32  g_bvy;
static int  g_flash;               /* full-screen flash frames */
static u8   g_flash_col;
static int  g_over_t;              /* frames since crash */
static int  g_grounded;
static int  g_save_done;
static int  g_invuln;              /* revive invincibility frames */
static u32  g_speed;               /* pipe speed, 8.8 fixed px/frame */
static int  g_gap_h;               /* current vertical gap size */
static s32  g_px[MAXPIPES];        /* pipe x, 8.8 fixed */
static s16  g_gap[MAXPIPES];
static u8   g_scored[MAXPIPES];
static u8   g_con[MAXPIPES][3];    /* coin active flags */
static s16  g_cox[MAXPIPES][3];    /* coin x offset from pipe left */
static s16  g_coy[MAXPIPES][3];    /* coin y (top-left) */

/* particles */
static s16 g_pt_x[MAX_PART], g_pt_y[MAX_PART];
static s8  g_pt_vx[MAX_PART], g_pt_vy[MAX_PART];
static u8  g_pt_life[MAX_PART], g_pt_col[MAX_PART];

static void flap(void);
static void snd_hit(void);

static int blink(void) { return (int)((g_frame >> 5) & 1); }
static int wing(void) { return ((g_frame >> 3) & 1) ? 3 : 5; }

/* ------------------------------------------------------------------ */
/* background pieces                                                   */
/* ------------------------------------------------------------------ */

static const u8 HILL_FAR[120] = {
    26, 27, 28, 29, 30, 30, 31, 31, 32, 32, 32, 32, 32, 32, 32, 32, 31, 31, 30, 29,
    29, 28, 28, 27, 27, 26, 25, 25, 25, 24, 24, 24, 24, 24, 24, 24, 25, 25, 25, 26,
    26, 27, 27, 27, 28, 28, 29, 29, 29, 29, 30, 30, 29, 29, 29, 29, 28, 28, 27, 27,
    26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 13, 12, 11, 10, 9, 9,
    8, 8, 7, 6, 6, 6, 5, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5,
    5, 6, 6, 7, 8, 8, 9, 10, 11, 12, 14, 15, 16, 17, 18, 20, 21, 22, 23, 25,
};

static const u8 HILL_NEAR[80] = {
    19, 19, 19, 19, 19, 18, 18, 18, 17, 17, 16, 16, 15, 15, 14, 14, 13, 13, 13, 13,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 10, 10, 9,
    8, 8, 7, 6, 5, 4, 3, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
    1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20,
};

static void draw_cloud(int x, int y, int kind)
{
    if (kind == 0) {
        rect(x + 8, y - 3, 10, 4, C_CLOUD);
        rect(x + 4, y, 22, 5, C_CLOUD);
        rect(x, y + 5, 32, 5, C_CLOUD);
        rect(x + 4, y + 10, 24, 2, C_CLOUD_SH);
    } else {
        rect(x + 5, y - 2, 8, 3, C_CLOUD);
        rect(x + 3, y, 14, 4, C_CLOUD);
        rect(x, y + 4, 22, 4, C_CLOUD);
        rect(x + 3, y + 8, 16, 2, C_CLOUD_SH);
    }
}

static void draw_hills(void)
{
    int off = (int)((g_scroll >> 2) % 120u);
    for (int i = 0; i < 120; i++) {
        int idx = i + off;
        if (idx >= 120) idx -= 120;
        int h = HILL_FAR[idx];
        rect(i * 2, GROUND_Y - h, 2, h, C_HILL_FAR);
    }
    off = (int)((g_scroll >> 1) % 80u);
    for (int i = 0; i < 120; i++) {
        int idx = (i + off) % 80;
        int h = HILL_NEAR[idx] + 2;
        rect(i * 2, GROUND_Y - h, 2, h, C_HILL_NEAR);
    }
}

static void draw_backdrop(void)
{
    rect(0, 0, 240, 44, C_SKY_TOP);
    rect(0, 44, 240, 44, C_SKY);
    rect(0, 88, 240, GROUND_Y - 88, C_SKY_LOW);

    /* sun with soft halo */
    rect(196, 8, 22, 28, C_SUN);
    rect(190, 12, 34, 20, C_SUN);
    rect(200, 6, 14, 32, C_SUN);
    rect(198, 12, 18, 20, C_WHT);
    rect(200, 10, 14, 24, C_WHT);
    rect(194, 16, 26, 12, C_WHT);

    /* drifting clouds */
    static const s16 cl_x[5] = { 20, 120, 205, 62, 168 };
    static const s16 cl_y[5] = { 16, 34, 56, 74, 24 };
    static const u8  cl_s[5] = { 3, 5, 2, 4, 6 };
    static const u8  cl_k[5] = { 0, 1, 0, 1, 1 };
    for (int i = 0; i < 5; i++) {
        int x = (int)((g_scroll * cl_s[i]) >> 5) % 300;
        int cx = cl_x[i] - x;
        if (cx < -40) cx += 300;
        draw_cloud(cx, cl_y[i], cl_k[i]);
    }
    draw_hills();
}

static void draw_ground(void)
{
    rect(0, GROUND_Y, 240, 3, C_GRASS);
    rect(0, GROUND_Y + 3, 240, 1, C_GRASS_D);
    rect(0, GROUND_Y + 4, 240, 16, C_DIRT);
    int off = (int)(g_scroll & 15u) & ~1;
    for (int x = -16 + (16 - off); x < 240; x += 16) {
        rect(x, GROUND_Y + 8, 8, 2, C_DIRT_D);
        rect(x + 8, GROUND_Y + 8, 4, 1, C_DIRT_L);
    }
    for (int x = -16 + off; x < 240; x += 16) {
        rect(x, GROUND_Y + 14, 8, 2, C_DIRT_D);
        rect(x + 8, GROUND_Y + 14, 4, 1, C_DIRT_L);
    }
}

static void draw_pipe(int x, int gy)
{
    int lipx = (x - 2) & ~1;
    int gh = g_gap_h;
    int body_h = gy - LIP_H;
    if (body_h > 0) {
        rect(x, 0, PIPE_W, body_h, C_PIPE);
        rect(x, 0, 2, body_h, C_PIPE_L);
        rect(x + 4, 0, 2, body_h, C_PIPE_L);
        rect(x + PIPE_W - 2, 0, 2, body_h, C_PIPE_D);
        rect(x + PIPE_W - 6, 0, 2, body_h, C_PIPE_D);
    }
    rect(lipx, gy - LIP_H, PIPE_W + 4, LIP_H, C_PIPE);
    rect(lipx, gy - LIP_H, PIPE_W + 4, 1, C_PIPE_L);
    rect(lipx, gy - LIP_H, 2, LIP_H, C_PIPE_L);
    rect(lipx + PIPE_W + 2, gy - LIP_H, 2, LIP_H, C_PIPE_D);
    rect(lipx, gy - 1, PIPE_W + 4, 1, C_PIPE_D);

    int by = gy + gh;
    rect(lipx, by, PIPE_W + 4, LIP_H, C_PIPE);
    rect(lipx, by, 2, LIP_H, C_PIPE_L);
    rect(lipx + PIPE_W + 2, by, 2, LIP_H, C_PIPE_D);
    rect(lipx, by + LIP_H - 1, PIPE_W + 4, 1, C_PIPE_D);
    int body_y = by + LIP_H;
    int body2 = GROUND_Y - body_y;
    if (body2 > 0) {
        rect(x, body_y, PIPE_W, body2, C_PIPE);
        rect(x, body_y, 2, body2, C_PIPE_L);
        rect(x + 4, body_y, 2, body2, C_PIPE_L);
        rect(x + PIPE_W - 2, body_y, 2, body2, C_PIPE_D);
        rect(x + PIPE_W - 6, body_y, 2, body2, C_PIPE_D);
    }
}

/* ------------------------------------------------------------------ */
/* particles                                                           */
/* ------------------------------------------------------------------ */

static void spawn_burst(int x, int y, int count, u8 col, int speed)
{
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < MAX_PART; j++) {
            if (g_pt_life[j]) continue;
            u32 r = rng_next();
            g_pt_x[j] = (s16)x;
            g_pt_y[j] = (s16)y;
            g_pt_vx[j] = (s8)((int)((r >> 8) % (u32)(2 * speed + 1)) - speed);
            g_pt_vy[j] = (s8)((int)((r >> 16) % (u32)(2 * speed + 1)) - speed);
            g_pt_life[j] = (u8)(12 + ((r >> 24) & 7));
            g_pt_col[j] = (i & 1) ? C_WHT : col;
            break;
        }
    }
}

static void update_particles(void)
{
    for (int j = 0; j < MAX_PART; j++) {
        if (!g_pt_life[j]) continue;
        g_pt_x[j] += g_pt_vx[j];
        g_pt_y[j] += g_pt_vy[j];
        g_pt_vy[j]++;
        g_pt_life[j]--;
    }
}

static void draw_particles(void)
{
    for (int j = 0; j < MAX_PART; j++) {
        if (!g_pt_life[j]) continue;
        rect(g_pt_x[j], g_pt_y[j], 2, 2, g_pt_col[j]);
    }
}

/* ------------------------------------------------------------------ */
/* world setup                                                         */
/* ------------------------------------------------------------------ */

static int rnd_gap(void)
{
    u32 r = rng_next();
    int g = 18 + (int)((r >> 16) & 31u);      /* 18..49 */
    int maxg = GROUND_Y - g_gap_h - 30;
    if (g > maxg) g = maxg;
    return g;
}

static void spawn_slot_coins(int i)
{
    int gap = g_gap[i];
    int gh = g_gap_h;
    int type = (int)((rng_next() >> 20) % 3u);
    int cy = gap + (gh - 10) / 2;
    int lo = gap + 4, hi = gap + gh - 14;
    for (int k = 0; k < 3; k++) g_con[i][k] = 0;

    if (type == 0) {                 /* 3-coin vertical line in the gap */
        int ys[3];
        ys[0] = cy - 16; ys[1] = cy; ys[2] = cy + 16;
        for (int k = 0; k < 3; k++) {
            int y = ys[k];
            if (y < lo) y = lo;
            if (y > hi) y = hi;
            g_cox[i][k] = 7;
            g_coy[i][k] = (s16)y;
            g_con[i][k] = 1;
        }
    } else if (type == 1) {          /* 2-coin diagonal */
        int ys[2];
        ys[0] = cy + 9; ys[1] = cy - 9;
        int xs[2];
        xs[0] = 2; xs[1] = 13;
        for (int k = 0; k < 2; k++) {
            int y = ys[k];
            if (y < lo) y = lo;
            if (y > hi) y = hi;
            g_cox[i][k] = (s16)xs[k];
            g_coy[i][k] = (s16)y;
            g_con[i][k] = 1;
        }
    } else {                         /* 2-coin horizontal pair */
        int y = cy;
        if (y < lo) y = lo;
        if (y > hi) y = hi;
        g_cox[i][0] = 2;  g_coy[i][0] = (s16)y; g_con[i][0] = 1;
        g_cox[i][1] = 13; g_coy[i][1] = (s16)y; g_con[i][1] = 1;
    }
}

static void pipes_reset(int first_x)
{
    for (int i = 0; i < MAXPIPES; i++) {
        g_px[i] = (s32)(first_x + i * PIPE_SPACING) << 8;
        g_gap[i] = (s16)rnd_gap();
        g_scored[i] = 0;
        spawn_slot_coins(i);
    }
}

static void bird_reset(void)
{
    g_by = 64 * 256;
    g_bvy = 0;
    g_grounded = 0;
    g_invuln = 0;
}

static void clear_particles(void)
{
    for (int j = 0; j < MAX_PART; j++) g_pt_life[j] = 0;
}

/* ------------------------------------------------------------------ */
/* state transitions                                                   */
/* ------------------------------------------------------------------ */

static void to_title(void)
{
    g_state = ST_TITLE;
    bird_reset();
    g_by = 90 * 256;
    g_over_t = 0;
    g_flash = 0;
    g_invuln = 0;
}

static void to_ready(void)
{
    g_state = ST_READY;
    g_score = 0;
    g_coins = 0;
    g_revives_used = 0;
    g_new_best = 0;
    g_newbest_t = 0;
    g_gap_h = 58;
    g_speed = 256;
    g_best_at_start = g_best;
    bird_reset();
    clear_particles();
    g_seed = (g_seed ^ (g_frame * 2654435761u)) | 1u;
    pipes_reset(460);                /* kept offscreen during READY */
    g_flash = 0;
}

static void to_play(void)
{
    g_state = ST_PLAY;
    g_gap_h = 58;
    g_speed = 256;
    pipes_reset(244);
    flap();
}

static void die(void)
{
    g_state = ST_OVER;
    g_over_t = 0;
    g_flash = 3;
    g_flash_col = C_WHT;
    g_grounded = 0;
    g_invuln = 0;
    g_save_done = 0;
    g_bvy = -320;                    /* small death hop */
    snd_hit();
    jingle_play(J_DIE, (u8)(sizeof(J_DIE) / sizeof(J_DIE[0])));
    if (g_score > g_best) g_best = g_score;
}

__attribute__((noinline)) static void try_revive(void)
{
    if (g_revives_used >= MAX_REVIVES || g_coins < REVIVE_COST) {
        snd_deny();
        return;
    }
    g_coins -= REVIVE_COST;
    g_revives_used++;

    /* find the nearest pipe the bird is at / approaching and respawn in its gap */
    int target = -1;
    int best_px = 0x7FFFFFFF;
    for (int i = 0; i < MAXPIPES; i++) {
        int px = g_px[i] >> 8;
        if (px + PIPE_W + 8 >= BIRD_X && px < best_px) {
            best_px = px;
            target = i;
        }
    }
    int ty = 64;
    if (target >= 0) ty = g_gap[target] + g_gap_h / 2 - 5;
    if (ty < 8) ty = 8;
    if (ty > GROUND_Y - 24) ty = GROUND_Y - 24;

    g_by = (s32)ty << 8;
    g_bvy = FLAP_V;
    g_state = ST_PLAY;
    g_over_t = 0;
    g_grounded = 0;
    g_invuln = 110;
    g_flash = 2;
    g_flash_col = C_MINT;
    spawn_burst(BIRD_X + 6, ty + 5, 12, C_MINT, 2);
    jingle_play(J_REVIVE, (u8)(sizeof(J_REVIVE) / sizeof(J_REVIVE[0])));
}

static void flap(void)
{
    g_bvy = FLAP_V;
    snd_flap();
}

/* ------------------------------------------------------------------ */
/* update                                                              */
/* ------------------------------------------------------------------ */

static void add_score(void)
{
    g_score++;
    snd_score();
    if (g_score > g_best) {
        g_best = g_score;
        if (g_score > g_best_at_start && !g_new_best) {
            g_new_best = 1;
            g_newbest_t = 150;
            jingle_play(J_NEWBEST, (u8)(sizeof(J_NEWBEST) / sizeof(J_NEWBEST[0])));
        }
    }
}

static void collect_coin(int i, int k)
{
    g_con[i][k] = 0;
    g_coins++;
    g_total_coins++;
    if (g_total_coins > 9999) g_total_coins = 9999;
    int cx = (g_px[i] >> 8) + g_cox[i][k] + 5;
    int cy = g_coy[i][k] + 5;
    spawn_burst(cx, cy, 6, C_COIN, 2);
    jingle_play(J_COIN, (u8)(sizeof(J_COIN) / sizeof(J_COIN[0])));
}

static void update_play(void)
{
    if (g_pressed & KEY_START) {
        g_state = ST_PAUSE;
        return;
    }
    if (g_pressed & KEY_A) flap();

    /* progressive difficulty: faster pipes, slightly tighter gap */
    g_speed = 256u + (g_score > 4 ? (u32)(g_score - 4) * 3u : 0u);
    if (g_speed > 384u) g_speed = 384u;
    int gh = 58 - g_score / 4;
    if (gh < 48) gh = 48;
    g_gap_h = gh;
    if (g_newbest_t > 0) g_newbest_t--;

    g_bvy += GRAV;
    if (g_bvy > MAXFALL) g_bvy = MAXFALL;
    g_by += g_bvy;
    if (g_by < -8 * 256) { g_by = -8 * 256; if (g_bvy < 0) g_bvy = 0; }
    int sy = g_by >> 8;
    if (g_invuln > 0) g_invuln--;

    /* scroll pipes and world */
    g_scroll += 1u + (g_speed >> 8);
    int maxx = -100000;
    for (int i = 0; i < MAXPIPES; i++) {
        g_px[i] -= (s32)g_speed;
        if (g_px[i] > maxx) maxx = g_px[i];
    }
    for (int i = 0; i < MAXPIPES; i++) {
        if (g_px[i] < -(PIPE_W + 8) * 256) {
            g_px[i] = (s32)(maxx + PIPE_SPACING * 256);
            maxx = g_px[i];
            g_gap[i] = (s16)rnd_gap();
            g_scored[i] = 0;
            spawn_slot_coins(i);
        }
    }

    /* scoring, coins, collisions */
    for (int i = 0; i < MAXPIPES; i++) {
        int px = g_px[i] >> 8;
        if (!g_scored[i] && px + PIPE_W / 2 < BIRD_X + 6) {
            g_scored[i] = 1;
            add_score();
        }
        for (int k = 0; k < 3; k++) {
            if (!g_con[i][k]) continue;
            int cx = px + g_cox[i][k];
            int cy = g_coy[i][k];
            if (cx < BIRD_X + 15 && cx + 10 > BIRD_X - 2 &&
                cy < sy + 13 && cy + 10 > sy - 2) {
                collect_coin(i, k);
            }
        }
        if (g_invuln == 0 && BIRD_X + 10 > px && BIRD_X + 2 < px + PIPE_W) {
            if (sy + 2 < g_gap[i] || sy + 8 > g_gap[i] + g_gap_h) {
                die();
                return;
            }
        }
    }
    if (sy + 10 >= GROUND_Y) {
        if (g_invuln > 0) {
            g_by = (s32)(GROUND_Y - 10) << 8;
            if (g_bvy > 0) g_bvy = -220;
        } else {
            g_by = (s32)(GROUND_Y - 10) << 8;
            die();
            return;
        }
    }
    update_particles();
}

static void update_over(void)
{
    if (!g_grounded) {
        g_bvy += GRAV;
        if (g_bvy > MAXFALL) g_bvy = MAXFALL;
        g_by += g_bvy;
        if ((g_by >> 8) + 10 >= GROUND_Y) {
            g_by = (s32)(GROUND_Y - 10) << 8;
            g_bvy = 0;
            g_grounded = 1;
            if (!g_save_done) { save_game(); g_save_done = 1; }
        }
    }
    g_over_t++;
    update_particles();
    if (g_grounded && g_over_t > 24) {
        if (g_pressed & KEY_B) {
            try_revive();
        } else if (g_pressed & KEY_A) {
            to_ready();
        } else if (g_pressed & KEY_START) {
            to_title();
        }
    }
}

static void update(void)
{
    u16 keys = (u16)(~REG_KEYINPUT) & 0x03FFu;
    g_pressed = keys & (u16)~g_keys_prev;
    g_keys_prev = keys;
    g_frame++;
    update_sfx();
    g_scroll++;

    switch (g_state) {
    case ST_TITLE:
        if (g_pressed & (KEY_A | KEY_START)) {
            jingle_play(J_START, (u8)(sizeof(J_START) / sizeof(J_START[0])));
            to_ready();
        }
        break;

    case ST_READY:
        if (g_pressed & (KEY_A | KEY_START)) to_play();
        break;

    case ST_PAUSE:
        if (g_pressed & (KEY_START | KEY_A)) g_state = ST_PLAY;
        else if (g_pressed & KEY_B) to_title();
        break;

    case ST_PLAY:
        update_play();
        break;

    case ST_OVER:
        update_over();
        break;
    }
}

/* ------------------------------------------------------------------ */
/* draw                                                                */
/* ------------------------------------------------------------------ */

static void draw_hud(void)
{
    /* score, big and centered */
    char sb[12];
    char *p = app_num(sb, g_score);
    *p = 0;
    text_big_c(2, 4, C_WHT, C_BLK, C_SKY_TOP, sb);

    /* coins (top-left) */
    draw_coin(4, 3, (int)((g_frame >> 3) & 1));
    char cb[16];
    p = app_num(cb, g_coins);
    *p = 0;
    text_big(18, 4, 2, C_YEL, C_BLK, C_SKY_TOP, cb);

    /* revives left */
    int rev = MAX_REVIVES - g_revives_used;
    char rb[16];
    p = app_str(rb, "REV ");
    p = app_num(p, rev);
    *p = 0;
    text_sh(4, 16, 1, rev > 0 ? C_MINT : C_GRAY, C_BLK, rb);

    /* best (top-right) */
    char bb[24];
    p = app_str(bb, "BEST ");
    p = app_num(p, g_best);
    *p = 0;
    text_sh(236 - text_w(bb, 1), 5, 1, C_WHT, C_BLK, bb);

    if (g_new_best && g_newbest_t > 0 && !blink())
        text_sh_c(27, 1, C_ORG, C_BLK, "NEW BEST!");
}

static void draw_world(void)
{
    draw_backdrop();
    for (int i = 0; i < MAXPIPES; i++) {
        int px = g_px[i] >> 8;
        if (px > 240 || px < -PIPE_W - 4) continue;
        draw_pipe(px, g_gap[i]);
        for (int k = 0; k < 3; k++) {
            if (!g_con[i][k]) continue;
            int anim = (int)(((g_frame >> 3) + k + i) & 1);
            draw_coin(px + g_cox[i][k], g_coy[i][k], anim);
        }
    }
    draw_particles();
    draw_ground();

    /* bird */
    int sy = g_by >> 8;
    if (g_invuln > 0 && ((g_frame >> 1) & 1)) {
        /* blink while invincible: skip drawing this frame */
    } else {
        draw_bird(BIRD_X, sy, 1, wing());
    }
}

static void draw_panel(void)
{
    rect(30, 18, 180, 126, C_BLK);
    rect(32, 20, 176, 120, C_PANEL);
    rect(32, 20, 176, 2, C_PANEL_L);
    rect(32, 138, 176, 2, C_PANEL_L);
    rect(32, 20, 2, 120, C_PANEL_L);
    rect(206, 20, 2, 120, C_PANEL_L);

    rect(34, 22, 172, 16, C_RED_D);
    rect(34, 36, 172, 2, C_BLK);
    text_big_c(24, 2, C_YEL, C_BLK, C_RED, "GAME OVER");

    char b[40];
    char *p;

    /* score */
    p = app_str(b, "SCORE"); *p = 0;
    text_sh(48, 44, 1, C_WHT, C_BLK, b);
    num_right(194, 41, 2, C_YEL, g_score);

    /* best */
    p = app_str(b, g_new_best ? "NEW BEST!" : "BEST"); *p = 0;
    if (g_new_best) text_sh(48, 58, 1, blink() ? C_ORG : C_YEL, C_BLK, b);
    else            text_sh(48, 58, 1, C_WHT, C_BLK, b);
    num_right(194, 55, 2, g_new_best ? C_ORG : C_YEL, g_best);

    /* coins */
    draw_coin(42, 69, (int)((g_frame >> 3) & 1));
    p = app_str(b, "COINS"); *p = 0;
    text_sh(56, 72, 1, C_WHT, C_BLK, b);
    num_right(194, 69, 2, C_YEL, g_coins);

    rect(46, 82, 148, 1, C_PANEL_L);

    /* revive prompt */
    int can_rev = (g_revives_used < MAX_REVIVES) && (g_coins >= REVIVE_COST);
    if (g_revives_used >= MAX_REVIVES) {
        text_sh_c(88, 1, C_GRAY, C_BLK, "REVIVES EXHAUSTED FOR THIS RUN");
    } else if (can_rev) {
        p = app_str(b, "[B] REVIVE  -  "); p = app_num(p, REVIVE_COST); p = app_str(p, " COINS"); *p = 0;
        text_sh_c(88, 1, blink() ? C_MINT : C_WHT, C_BLK, b);
    } else {
        p = app_str(b, "NEED "); p = app_num(p, REVIVE_COST - g_coins); p = app_str(p, " MORE COINS TO REVIVE"); *p = 0;
        text_sh_c(88, 1, C_GRAY, C_BLK, b);
    }

    /* retry / menu */
    int ready = g_grounded && g_over_t > 24;
    if (ready) text_sh_c(99, 1, blink() ? C_PANEL_L : C_WHT, C_BLK, "[A] RETRY     [START] MENU");
    else       text_sh_c(99, 1, C_GRAY, C_BLK, "[A] RETRY     [START] MENU");

    /* rank */
    const char *rank = "ROOKIE";
    if (g_score >= 30) rank = "LEGEND";
    else if (g_score >= 15) rank = "ACE";
    else if (g_score >= 7) rank = "PRO";
    p = app_str(b, "RANK: "); p = app_str(p, rank); *p = 0;
    text_sh_c(112, 1, C_YEL, C_BLK, b);

    /* lifetime coins */
    p = app_str(b, "TOTAL COINS "); p = app_num(p, g_total_coins); *p = 0;
    text_sh_c(123, 1, C_GRAY, C_BLK, b);
}

static void draw_pause_panel(void)
{
    rect(44, 46, 152, 66, C_BLK);
    rect(46, 48, 148, 62, C_PANEL);
    rect(46, 48, 148, 2, C_PANEL_L);
    rect(46, 108, 148, 2, C_PANEL_L);
    rect(46, 48, 2, 62, C_PANEL_L);
    rect(192, 48, 2, 62, C_PANEL_L);
    text_big_c(56, 2, C_YEL, C_BLK, C_PANEL_L, "PAUSED");
    text_sh_c(80, 1, C_WHT, C_BLK, "START OR A : RESUME");
    text_sh_c(92, 1, C_GRAY, C_BLK, "B : QUIT TO MENU");
}

static void draw_title(void)
{
    draw_backdrop();
    draw_ground();

    text_big_c(6, 4, C_YEL, C_BLK, C_YEL_D, "FLAPPY");
    text_big_c(29, 4, C_YEL, C_BLK, C_YEL_D, "BIRD");
    text_sh_c(53, 1, C_WHT, C_BLK, "GBA EDITION");

    int bob = ((g_frame >> 4) & 1) ? -2 : 0;
    draw_bird(106, 64 + bob, 2, wing());

    text_sh_c(92, 1, C_WHT, C_BLK, "MADE BY HEMANT BHATTARAI");
    text_sh_c(100, 1, C_YEL, C_BLK, "GITHUB.COM/HEMANTABHATTARAI5I");

    if (!blink()) text_big_c(110, 2, C_WHT, C_BLK, C_PANEL, "PRESS START");

    char b[40];
    char *p = app_str(b, "BEST "); p = app_num(p, g_best);
    p = app_str(p, "    TOTAL COINS "); p = app_num(p, g_total_coins); *p = 0;
    text_sh_c(126, 1, C_WHT, C_BLK, b);
}

static void draw_ready(void)
{
    draw_backdrop();
    draw_ground();

    text_big_c(12, 4, C_ORG, C_BLK, C_RED_D, "GET READY");

    int bob = ((g_frame >> 4) & 1) ? -2 : 0;
    draw_bird(BIRD_X, (g_by >> 8) + bob, 1, wing());

    if (!blink()) text_big_c(94, 2, C_WHT, C_BLK, C_PANEL, "TAP A TO FLAP");
    text_sh_c(116, 1, C_YEL, C_BLK, "COLLECT COINS  -  3 COINS = 1 REVIVE");
    text_sh_c(126, 1, C_WHT, C_BLK, "PRESS B ON GAME OVER TO REVIVE");
}

static void draw(void)
{
    if (g_flash > 0) {
        clear_page(back(), g_flash_col);
        g_flash--;
        return;
    }
    /* Every normal scene paints an opaque backdrop, so skip the redundant
       38 KB VRAM clear each frame. */
    switch (g_state) {
    case ST_TITLE:
        draw_title();
        break;
    case ST_READY:
        draw_ready();
        break;
    case ST_PAUSE:
        draw_world();
        draw_hud();
        draw_pause_panel();
        break;
    case ST_OVER:
        draw_world();
        if (g_grounded && g_over_t > 12) draw_panel();
        break;
    default:
        draw_world();
        draw_hud();
        break;
    }
}

/* ------------------------------------------------------------------ */

int main(void)
{
    REG_DISPCNT = 0x0404;   /* mode 4, page A, BG2 enabled */
    clear_page(PAGE_A, C_SKY);
    clear_page(PAGE_B, C_SKY);
    for (int i = 0; i < C_COUNT; i++) BG_PALETTE[i] = PAL_DATA[i];
    snd_init();
    load_save();
    to_title();

    for (;;) {
        /* wait for VBlank (REG_VCOUNT reaches 160), then swap pages so the
         * LCD is not scanning, giving tear-free 60 FPS */
        while (REG_VCOUNT >= 160) {}
        while (REG_VCOUNT < 160) {}
        flip();
        update();
        draw();
    }
    return 0;   /* not reached */
}
