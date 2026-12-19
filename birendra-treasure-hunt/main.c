/* Birendra Treasure Hunt: Demons of the Campus
 * A top-down action / treasure-hunt game for Game Boy Advance
 *
 * Setting: Birendra Multiple Campus, Bharatpur, Chitwan (Tribhuvan University)
 *   6 zones, each hiding three sacred relics guarded by demons.
 *   Collect all relics to open the portal to the next zone.
 *   Talk to staff NPCs for clues & healing, shoot demons with the
 *   relic gun, and defeat the Demon King in Birendra Bhawan to recover
 *   the stolen treasure of the campus.
 *
 * Controls:
 *   D-PAD  move / aim          A  shoot (hold for auto-fire)
 *   B      talk to NPC         START  pause
 *
 * Video: mode 4 (240x160 8bpp paletted), double-buffered page flip
 * Sound: GBA PSG square/noise channels + jingle sequencer
 * Save : best score in SRAM (0x0E000000)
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
/* Level maps and dialogue are inlined for this source-only release. */
/* Birendra Treasure Hunt - level maps and NPC dialogue
 *
 * Map legend (30 columns x 20 rows, 16x16 px tiles):
 *   D dark stone boundary (solid)     # brick wall (solid)
 *   . tiled floor                     g grass         p path
 *   w water (solid)                   T tree (solid)  b desk/bench (solid)
 *   R bookshelf (solid)               r red carpet    l lab floor
 *   Q exit portal tile
 * Entities:
 *   P player start   N NPC   e imp demon   f gunner demon   B boss demon
 *   X treasure relic H heart c coin
 */
#ifndef LEVELS_H
#define LEVELS_H

#define NUM_LEVELS 6

typedef struct {
    const char *name;          /* level name */
    const char *tagline;       /* intro subtitle */
    const char *hint1;         /* intro objective line 1 */
    const char *hint2;         /* intro objective line 2 */
    const char *npc_name;      /* speaker name in dialogue */
    const char *const *npc_lines;
    int npc_line_count;
    int entity_on_path;        /* 1 = tiles under entities become sidewalk */
    const char *const *map;    /* 20 rows of 30 chars */
} LevelDef;

/* ------------------------------------------------------------------ */
/* Level 1 - Main Gate, Bharatpur, Chitwan                             */
/* ------------------------------------------------------------------ */
static const char *const MAP_L1[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "DggggggggggppppppppggggggggggD",
    "DgTTgggggggppppppppggggggggggD",
    "DgTggTgTgTgggppppggTgTgTggTTgD",
    "DggggggggggTgppppggggggggggTgD",
    "DggggggggegggppppggegggggggggD",
    "DggTgXgTgggggppppggggTgegTgggD",
    "DgggggggggggcppppcggggggggTggD",
    "DgppppppppppppppppppppppppppgD",
    "DgpppppcppppppwwpppppppcppppgD",
    "DgpppppNppppppwwpppppppppXppgD",
    "DgppppppppppppppppppppppppppgD",
    "DggggggggggggppppggggggggggggD",
    "DgggggggggggcpcppcgggggggggTgD",
    "DggTTgggTgTggppppggTgTgggTgTgD",
    "DggggggggggggppppgggggggeggggD",
    "DgggggggHggggppppggXgggggggggD",
    "DgggTggggTgggpPppggggTggTggggD",
    "DggggggggggggppppggggggggggggD",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* Level 2 - Chitwan High School (where the campus began in 2022 BS)   */
/* ------------------------------------------------------------------ */
static const char *const MAP_L2[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "D.........#.........#........D",
    "D.b.b.b.b.#.b.b.b.b.#.b.b.b..D",
    "D......e..#.........#....X...D",
    "D....N....#....X....#........D",
    "D.b.b.b.b.#.b.b.b.b.#.b.b.b..D",
    "D.........#.....e...#........D",
    "D.........#.........#........D",
    "D###..########..########..###D",
    "D............................D",
    "D.RR..cRR.c..eP...c...fR..cR.D",
    "D............................D",
    "D###..########..########..###D",
    "D.........#......c..#........D",
    "D.b.b.b.b.#.b.b.b.b.#.b.b.c..D",
    "D.....X...#...cf....#...e....D",
    "D.b.H.b.b.#.b.b.b.b.#.b.b.bH.D",
    "D.........#.........#........D",
    "D.........#.........#........D",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* Level 3 - Academic Block                                            */
/* ------------------------------------------------------------------ */
static const char *const MAP_L3[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "D.........#..rrrr..#.........D",
    "D.........#..rrrr..#.........D",
    "D..b..b.b.r..rcrr..r..b..b.b.D",
    "D...X.....rb.rrrr.br.....X...D",
    "D.........#..rrcr..#.........D",
    "D###..#####..rrrr..#####..###D",
    "D.........#..rNrr..#.........D",
    "D...e.....#..rrrr..#.......H.D",
    "D..b..b.b.#b.rcrr.b#....e....D",
    "Drrrrrcrrrr..rrrrf.rrrrrcrrrrD",
    "D.........#..errr..#.........D",
    "D.........#..rcrr..#.........D",
    "D###..#####..rrrr..#####..###D",
    "D.........#..rrcr..#..f......D",
    "D...H.....rb.rrrr.br.........D",
    "D..b..beb.r..rrrr..r..b.Xb.b.D",
    "D.........#..rPcr..#...e.....D",
    "D.........#..rrrr..#.........D",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* Level 4 - Central Library                                           */
/* ------------------------------------------------------------------ */
static const char *const MAP_L4[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "D............rrrr............D",
    "D.RRRR..RRRR.rrrr..RRRR..RRR.D",
    "D...X....e.b.rrrr.b......X...D",
    "D............rrrr............D",
    "D.RRRR..RRRR.rrrr..RRRR..RRR.D",
    "D............rNrr....e.......D",
    "D............rrrr............D",
    "D..b....b....rcrr....b....b..D",
    "D.rrrrrrrrrrrrrrrrrrrrrrrrcr.D",
    "D.rcrrcrrrrrrrrrrrrrrrrcrrrr.D",
    "D............rcfr..........H.D",
    "D..b....b....rrrr....b....b..D",
    "D.RRRR..RRRR.rcrr..RRRR..RRR.D",
    "D.........e..rrrr.......e....D",
    "D...f........rrrr............D",
    "D.RRRR..RRRR.rrrr..RRRR..XRR.D",
    "D.H..........rPrr............D",
    "D............rrrr............D",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* Level 5 - Science Lab                                               */
/* ------------------------------------------------------------------ */
static const char *const MAP_L5[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "Dlllllllll#llllllll#lllllllllD",
    "DlllXlllll#llllllll#lllllllllD",
    "Dlblblblbl#lwllllwl#lblblblblD",
    "DlllllllllllllllfllllllllXlllD",
    "DlblblblblllllNllllllblblblblD",
    "Dlllllllll#llllllll#lllllllllD",
    "Dlllllllll#llllllll#####ll###D",
    "D###ll#####lllcllll#lllllllllD",
    "Dlllllllll#llllllll#lllllllllD",
    "Dllllcllll#lllcllll#lbfblclblD",
    "Dllllellll#llllllll#lblblblblD",
    "DlHlllllll#llwllwll#llllellHlD",
    "D###ll#####llllllll#lllllllllD",
    "DllllllllllllllelllllllwllwllD",
    "DlblblblblllllcllllllllllllllD",
    "Dlllllflll#llllllll#lllllXlllD",
    "Dlblblblbl#lllPlcll#lllllllllD",
    "Dlllllllll#llllllll#lllllllllD",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* Level 6 - Birendra Bhawan (Demon King's lair)                       */
/* ------------------------------------------------------------------ */
static const char *const MAP_L6[20] = {
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "D.........#.rrrrrr.#.........D",
    "D.........#.rrrrrr.#.........D",
    "D.Hb..b.b.#.rrBrrr.#.b..b.b..D",
    "D...X.....r.rrrrrr.r.....X...D",
    "D.........r.rrrrrr.r.........D",
    "D###..#####.r#rr#r.#####..###D",
    "D..b..b...#.rrrrrr.#...b..b..D",
    "D.........#.rcrrcr.#.........D",
    "D.w...c...r.rrrrrr.r...c...w.D",
    "D.w.......r.rrrrrr.r.......w.D",
    "D....f....#.rrrrrr.#....f....D",
    "D.........#.r#cr#r.#.........D",
    "D###..#####.rrrrrr.#####..###D",
    "D.........r.rrrrrr.r.........D",
    "D..b..b.b.r.rcrrcr.r.b..b.b..D",
    "D.........#Nrrrrrr.#.....X.H.D",
    "D.........#.rrPrrr.#.........D",
    "D.........#.rrrrrr.#.........D",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDDDD",
};

/* ------------------------------------------------------------------ */
/* NPC dialogue (3 lines per page, 54 chars max per line)              */
/* ------------------------------------------------------------------ */
static const char *const DLG_L1[] = {
    "WELCOME TO BIRENDRA MULTIPLE",
    "CAMPUS, BHARATPUR, CHITWAN!",
    "DEMONS INVADED AND STOLE",
    "OUR SACRED RELICS TONIGHT!",
    "TAKE THIS RELIC GUN AND HUNT",
    "THEM DOWN, BRAVE STUDENT!",
};
static const char *const DLG_L2[] = {
    "THIS IS CHITWAN HIGH SCHOOL,",
    "WHERE THE CAMPUS BEGAN IN",
    "2022 BS WITH JUST 14 STUDENTS",
    "IN THE NIGHT SHIFT.",
    "FIND THE RELICS BEFORE THE",
    "DEMONS CARRY THEM AWAY!",
};
static const char *const DLG_L3[] = {
    "BIRENDRA MULTIPLE CAMPUS HAS",
    "17 DEPARTMENTS AND OFFERS 24",
    "BACHELOR AND 8 MASTER PROGRAMS.",
    "DEMON GUNNERS SHOOT FIREBALLS:",
    "STRAFE AND SHOOT BACK, HERO!",
};
static const char *const DLG_L4[] = {
    "WELCOME TO THE CENTRAL LIBRARY",
    "OF TRIBHUVAN UNIVERSITY.",
    "THE BOOKSHELVES HIDE THREE",
    "SACRED RELICS. SEARCH WELL!",
    "THE PORTAL OPENS WHEN ALL",
    "RELICS ARE FOUND.",
};
static const char *const DLG_L5[] = {
    "THE SCIENCE LAB STILL STANDS!",
    "IMP DEMONS FALL TO 2 SHOTS.",
    "GUNNERS TAKE 3 - KEEP MOVING!",
    "GRAB HEARTS TO HEAL YOURSELF.",
    "THE DEMON KING AWAITS AHEAD...",
};
static const char *const DLG_L6[] = {
    "THANK YOU FOR SAVING ME, HERO!",
    "THE DEMON KING TOOK OUR GOLDEN",
    "TREASURE TO THE GRAND HALL.",
    "DEFEAT HIM AND FREE THE CAMPUS",
    "SPREAD ACROSS 19 BIGHAS!",
    "GO NOW - I WILL BE RIGHT HERE!",
};

#define ARR_LEN(a) ((int)(sizeof(a) / sizeof((a)[0])))

static const LevelDef LEVELS[NUM_LEVELS] = {
    {
        "MAIN GATE", "BHARATPUR, CHITWAN - CAMPUS ENTRANCE",
        "FIND 3 RELICS TO OPEN THE GATE",
        "TALK TO THE GUARD FOR A CLUE",
        "GUARD BAHADUR", DLG_L1, ARR_LEN(DLG_L1), 1, MAP_L1
    },
    {
        "CHITWAN HIGH SCHOOL", "WHERE THE CAMPUS BEGAN - 2022 BS",
        "FIND 3 RELICS IN THE OLD ROOMS",
        "EACH ROOM HAS A DOOR - WATCH OUT",
        "TEACHER SARASWATI", DLG_L2, ARR_LEN(DLG_L2), 0, MAP_L2
    },
    {
        "ACADEMIC BLOCK", "17 DEPARTMENTS - 24 + 8 PROGRAMS",
        "FIND 3 RELICS IN THE BLOCK",
        "FIREBALLS CAN BE DODGED",
        "PROFESSOR HIMAL", DLG_L3, ARR_LEN(DLG_L3), 0, MAP_L3
    },
    {
        "CENTRAL LIBRARY", "TRIBHUVAN UNIVERSITY LIBRARY",
        "FIND 3 RELICS IN THE SHELVES",
        "PORTAL OPENS WHEN ALL ARE FOUND",
        "LIBRARIAN GITA", DLG_L4, ARR_LEN(DLG_L4), 0, MAP_L4
    },
    {
        "SCIENCE LAB", "EXPERIMENTS AFTER DARK",
        "FIND 3 RELICS IN THE SCIENCE LAB",
        "HEARTS RESTORE 1 HEALTH",
        "SCIENTIST KIRAN", DLG_L5, ARR_LEN(DLG_L5), 0, MAP_L5
    },
    {
        "BIRENDRA BHAWAN", "LAIR OF THE DEMON KING",
        "FIND 3 RELICS AND DEFEAT BOSS",
        "THE DEMON KING GUARDS TREASURE",
        "CAMPUS CHIEF", DLG_L6, ARR_LEN(DLG_L6), 0, MAP_L6
    },
};

#endif


/* ------------------------------------------------------------------ */
/* video                                                               */
/* ------------------------------------------------------------------ */

#define PAGE_A ((u16*)0x06000000)
#define PAGE_B ((u16*)0x0600A000)
#define RGB15(r, g, b) ((u16)((r) | ((g) << 5) | ((b) << 10)))

#define MAP_W   30
#define MAP_H   20
#define TILE    16
#define WORLD_W (MAP_W * TILE)      /* 480 */
#define WORLD_H (MAP_H * TILE)      /* 320 */
#define VIEW_Y  12                  /* top HUD bar height */
#define VIEW_H  (160 - VIEW_Y)      /* 148 */

enum {
    C_BLK, C_WHT, C_GRY, C_GRY_D, C_GRY_L,
    C_NAVY, C_NAVY_D, C_NAVY_L,
    C_STONE, C_STONE_D, C_STONE_L,
    C_BRICK, C_BRICK_D, C_BRICK_L,
    C_GRASS, C_GRASS_D, C_GRASS_L,
    C_PATH, C_PATH_D, C_PATH_L,
    C_CARPET, C_CARPET_D,
    C_GOLD, C_GOLD_D, C_GOLD_L,
    C_WATER, C_WATER_D, C_WATER_L,
    C_WOOD, C_WOOD_D, C_WOOD_L,
    C_LEAF, C_LEAF_D, C_LEAF_L,
    C_SKIN, C_SKIN_D, C_HAIR,
    C_RED, C_RED_D, C_RED_L,
    C_BLUE, C_BLUE_D, C_BLUE_L,
    C_GREEN, C_GREEN_D, C_GREEN_L,
    C_PURPLE, C_PURPLE_D, C_PURPLE_L,
    C_PINK, C_ORANGE, C_YEL,
    C_FIRE, C_FIRE_D, C_ICE,
    C_TEAL, C_TEAL_D, C_LAB, C_LAB_D, C_LAB_L,
    C_SHADOW, C_BLOOD, C_COUNT
};

static const u16 PAL_DATA[C_COUNT] = {
    RGB15(2, 2, 4),      /* C_BLK */
    RGB15(31, 31, 31),   /* C_WHT */
    RGB15(18, 20, 24),   /* C_GRY */
    RGB15(10, 11, 16),   /* C_GRY_D */
    RGB15(27, 28, 30),   /* C_GRY_L */
    RGB15(5, 7, 18),     /* C_NAVY */
    RGB15(2, 3, 9),      /* C_NAVY_D */
    RGB15(12, 16, 34),   /* C_NAVY_L */
    RGB15(9, 10, 16),    /* C_STONE */
    RGB15(5, 6, 10),     /* C_STONE_D */
    RGB15(16, 17, 26),   /* C_STONE_L */
    RGB15(17, 8, 7),     /* C_BRICK */
    RGB15(10, 4, 4),     /* C_BRICK_D */
    RGB15(24, 15, 12),   /* C_BRICK_L */
    RGB15(9, 22, 10),    /* C_GRASS */
    RGB15(5, 14, 6),     /* C_GRASS_D */
    RGB15(15, 29, 14),   /* C_GRASS_L */
    RGB15(24, 21, 15),   /* C_PATH */
    RGB15(17, 14, 9),    /* C_PATH_D */
    RGB15(29, 27, 21),   /* C_PATH_L */
    RGB15(25, 5, 7),     /* C_CARPET */
    RGB15(15, 2, 4),     /* C_CARPET_D */
    RGB15(31, 25, 5),    /* C_GOLD */
    RGB15(20, 13, 2),    /* C_GOLD_D */
    RGB15(31, 31, 19),   /* C_GOLD_L */
    RGB15(5, 12, 25),    /* C_WATER */
    RGB15(3, 7, 16),     /* C_WATER_D */
    RGB15(13, 22, 31),   /* C_WATER_L */
    RGB15(17, 10, 6),    /* C_WOOD */
    RGB15(10, 5, 3),     /* C_WOOD_D */
    RGB15(25, 17, 10),   /* C_WOOD_L */
    RGB15(6, 17, 8),     /* C_LEAF */
    RGB15(3, 10, 4),     /* C_LEAF_D */
    RGB15(14, 26, 10),   /* C_LEAF_L */
    RGB15(28, 20, 14),   /* C_SKIN */
    RGB15(19, 12, 8),    /* C_SKIN_D */
    RGB15(6, 4, 4),      /* C_HAIR */
    RGB15(28, 6, 6),     /* C_RED */
    RGB15(16, 3, 4),     /* C_RED_D */
    RGB15(31, 15, 12),   /* C_RED_L */
    RGB15(6, 12, 27),    /* C_BLUE */
    RGB15(3, 6, 16),     /* C_BLUE_D */
    RGB15(15, 23, 31),   /* C_BLUE_L */
    RGB15(6, 21, 12),    /* C_GREEN */
    RGB15(3, 12, 6),     /* C_GREEN_D */
    RGB15(14, 30, 18),   /* C_GREEN_L */
    RGB15(17, 7, 25),    /* C_PURPLE */
    RGB15(9, 3, 15),     /* C_PURPLE_D */
    RGB15(27, 16, 31),   /* C_PURPLE_L */
    RGB15(31, 15, 22),   /* C_PINK */
    RGB15(31, 15, 4),    /* C_ORANGE */
    RGB15(31, 28, 8),    /* C_YEL */
    RGB15(31, 20, 4),    /* C_FIRE */
    RGB15(25, 8, 2),     /* C_FIRE_D */
    RGB15(18, 27, 31),   /* C_ICE */
    RGB15(5, 17, 20),    /* C_TEAL */
    RGB15(2, 9, 11),     /* C_TEAL_D */
    RGB15(20, 26, 26),   /* C_LAB */
    RGB15(12, 18, 19),   /* C_LAB_D */
    RGB15(27, 31, 31),   /* C_LAB_L */
    RGB15(6, 7, 10),     /* C_SHADOW */
    RGB15(18, 2, 3),     /* C_BLOOD */
};

static int g_page;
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

/* filled rectangle (even x / width, clipped) */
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

static inline void pset(int x, int y, u8 idx)
{
    if ((unsigned)x >= 240u || (unsigned)y >= 160u) return;
    u16 *p = back() + (u32)y * 120 + (u32)(x >> 1);
    u16 v = *p;
    if (x & 1) v = (u16)((v & 0x00FFu) | ((u16)idx << 8));
    else       v = (u16)((v & 0xFF00u) | idx);
    *p = v;
}

static inline u8 pget(int x, int y)
{
    if ((unsigned)x >= 240u || (unsigned)y >= 160u) return 0;
    u16 v = back()[(u32)y * 120 + (u32)(x >> 1)];
    return (x & 1) ? (u8)(v >> 8) : (u8)(v & 0xFF);
}

static void hline(int x, int y, int w, u8 idx)
{
    if ((unsigned)y >= 160u || w <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (x + w > 240) w = 240 - x;
    if (w <= 0) return;
    u16 pair = idx | ((u16)idx << 8);
    if (x & 1) { pset(x++, y, idx); w--; }
    u16 *p = back() + (u32)y * 120 + (u32)(x >> 1);
    while (w >= 2) { *p++ = pair; x += 2; w -= 2; }
    if (w) pset(x, y, idx);
}

static void vline(int x, int y, int h, u8 idx)
{
    if ((unsigned)x >= 240u) return;
    if (y < 0) { h += y; y = 0; }
    if (y + h > 160) h = 160 - y;
    for (int i = 0; i < h; i++) pset(x, y + i, idx);
}

/* ------------------------------------------------------------------ */
/* 3x5 pixel font                                                      */
/* ------------------------------------------------------------------ */

static const u16 FONT_NUM[10] = {
    0b111101101101111, 0b010110010010111, 0b111001111100111, 0b111001111001111,
    0b101101111001001, 0b111100111001111, 0b111100111101111, 0b111001010010010,
    0b111101111101111, 0b111101111001111,
};

static const u16 FONT_ALPHA[26] = {
    0b010101111101101, 0b110101110101110, 0b011100100100011, 0b110101101101110,
    0b111100110100111, 0b111100110100100, 0b011100101101011, 0b101101111101101,
    0b111010010010111, 0b011001001101010, 0b101101110101101, 0b100100100100111,
    0b101111111101101, 0b110101101101101, 0b010101101101010, 0b110101110100100,
    0b010101101010001, 0b110101110110101, 0b011100010001110, 0b111010010010010,
    0b101101101101111, 0b101101101101010, 0b101101111111101, 0b101101010101101,
    0b101101010010010, 0b111001010100111,
};

static u16 glyph(char c)
{
    if (c >= 'a' && c <= 'z') c = (char)(c - 32);
    if (c >= '0' && c <= '9') return FONT_NUM[c - '0'];
    if (c >= 'A' && c <= 'Z') return FONT_ALPHA[c - 'A'];
    switch (c) {
    case '!': return 0b010010010000010;
    case '-': return 0b000000111000000;
    case '.': return 0b000000000000010;
    case ',': return 0b000000000010100;
    case ':': return 0b000010000010000;
    case ';': return 0b000010000010100;
    case '/': return 0b001001010100100;
    case '+': return 0b000010111010000;
    case '=': return 0b000111000111000;
    case '?': return 0b110001010000010;
    case '<': return 0b001010100010001;
    case '>': return 0b100010001010100;
    case '[': return 0b110100100100110;
    case ']': return 0b011001001001011;
    case '\'': return 0b010010000000000;
    case '(': return 0b010100100100010;
    case ')': return 0b010001001001010;
    case '*': return 0b101010111010101;
    }
    return 0;
}

static int str_len(const char *s)
{
    int n = 0;
    while (s[n]) n++;
    return n;
}

static int text_w(const char *s, int scale)
{
    int n = str_len(s);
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

/* right-aligned 1x text ending just before x_right */
static void text_px_right(int x_right, int y, u8 col, const char *s)
{
    text_px(x_right - (str_len(s) * 4 - 1), y, col, s);
}

static void text_px_c(int y, u8 col, const char *s)
{
    text_px((240 - (str_len(s) * 4 - 1)) >> 1, y, col, s);
}

/* even scale (2, 4, ...) renderer: fast rectangle fills; x must be even */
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
    if (scale >= 2) x &= ~1;
    text_sh(x, y, scale, col, shadow, s);
}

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

/* word-wrap drawing at 1x (4px per char); returns y after last line */
static int text_wrap(int x, int y, int maxchars, int lh, u8 col, const char *s)
{
    char line[80];
    int len = 0;
    if (maxchars > 78) maxchars = 78;
    line[0] = 0;
    while (*s) {
        if (*s == '\n') {
            if (len) { line[len] = 0; text_px(x, y, col, line); y += lh; len = 0; }
            y += lh;
            s++;
            continue;
        }
        while (*s == ' ') s++;
        if (!*s) break;
        const char *w = s;
        int wl = 0;
        while (*s && *s != ' ' && *s != '\n') { s++; wl++; }
        if (len && len + 1 + wl > maxchars) {
            line[len] = 0;
            text_px(x, y, col, line);
            y += lh;
            len = 0;
        }
        if (wl > maxchars) wl = maxchars;
        if (len) line[len++] = ' ';
        for (int i = 0; i < wl; i++) line[len++] = w[i];
    }
    if (len) { line[len] = 0; text_px(x, y, col, line); y += lh; }
    return y;
}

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

/* ------------------------------------------------------------------ */
/* panels                                                              */
/* ------------------------------------------------------------------ */

static void panel(int x, int y, int w, int h, u8 fill, u8 border)
{
    x &= ~1; w &= ~1;
    rect(x, y, w, h, border);
    rect(x + 2, y + 2, w - 4, h - 4, fill);
    hline(x + 2, y + 2, w - 4, border);
}

/* ------------------------------------------------------------------ */
/* sprites (character maps)                                            */
/* ------------------------------------------------------------------ */

static u8 char_col(char c)
{
    switch (c) {
    case 'k': return C_BLK;
    case 'w': return C_WHT;
    case 'g': return C_GRY;
    case 'x': return C_GRY_D;
    case 'G': return C_GRY_L;
    case 'p': return C_PURPLE;
    case 'P': return C_PURPLE_L;
    case 'q': return C_PURPLE_D;
    case 'r': return C_RED;
    case 'R': return C_RED_L;
    case 'd': return C_RED_D;
    case 'v': return C_CARPET_D;
    case 'y': return C_YEL;
    case 'Y': return C_GOLD;
    case 'a': return C_GOLD_D;
    case 'A': return C_GOLD_L;
    case 'o': return C_ORANGE;
    case 'f': return C_FIRE;
    case 'F': return C_FIRE_D;
    case 's': return C_SKIN;
    case 'S': return C_SKIN_D;
    case 'h': return C_HAIR;
    case 't': return C_TEAL;
    case 'T': return C_TEAL_D;
    case 'i': return C_ICE;
    case 'b': return C_BLUE_L;
    case 'B': return C_BLUE;
    case 'n': return C_GREEN_L;
    case 'N': return C_GREEN;
    case 'm': return C_GREEN_D;
    case 'e': return C_TEAL_D;
    }
    return C_WHT;
}

static void draw_cmap(int x, int y, const char *const *map, int w, int h)
{
    for (int r = 0; r < h; r++) {
        const char *row = map[r];
        for (int c = 0; c < w; c++) {
            char ch = row[c];
            if (ch != '.' && ch) pset(x + c, y + r, char_col(ch));
        }
    }
}

/* imp demon 16x16 (two frames) */
static const char *const IMP_A[16] = {
    "................",
    "..k..........k..",
    ".kpk........kPk.",
    ".kPpk..kk..kppk.",
    ".kppkkppppkkppk.",
    "..kpppPppPpppk..",
    "..kppppppppppk..",
    ".kppkykppkkyppk.",
    ".kppkykppkkyppk.",
    ".kpppppkkpppppk.",
    "..kppppppppppk..",
    "..kprpppppprpk..",
    "...kppkkkkppk...",
    "...kppk..kppk...",
    "...kkk....kkk...",
    "................",
};
static const char *const IMP_B[16] = {
    "................",
    "..k..........k..",
    ".kpk........kPk.",
    ".kPpk..kk..kppk.",
    ".kppkkppppkkppk.",
    "..kpppPppPpppk..",
    "..kppppppppppk..",
    ".kppkykppkkyppk.",
    ".kppkykppkkyppk.",
    ".kpppppkkpppppk.",
    "..kppppppppppk..",
    "..kprpppppprpk..",
    "...kppkkkkppk...",
    "...kppk..kppk...",
    "..kkk......kkk..",
    "................",
};

/* gunner demon 16x16 */
static const char *const GUNNER_MAP[16] = {
    "................",
    "....k......k....",
    "...kqk....kqk...",
    "...kqqkkkkqqk...",
    "..kqqqqqqqqqqk..",
    "..kqrrqqqqrrqk..",
    "..kqqqqqqqqqqk..",
    ".kqqqkykkykqqqk.",
    ".kqqqkykkykqqqk.",
    ".kqqqqqqqqqqqqk.",
    "..kqqqRqqRqqqk..",
    "..kqqqqqqqqqqk..",
    "..kqqkqqqqkqqk..",
    "...kqqkkkkqqk...",
    "....kk....kk....",
    "................",
};

/* boss: Maha Rakshasa 24x24 */
static const char *const BOSS_MAP[24] = {
    "........................",
    "..kk................kk..",
    ".kRRk..............kRRk.",
    ".kRrRk....kkkk....kRrRk.",
    "..kRrRk..kRrrRk..kRrRk..",
    "..kRRrRkkRrrrrRkkRrRRk..",
    "...kkRrrrrrrrrrrrrRkk...",
    "....krrrrrrrrrrrrrrk....",
    "...krrrRrrrrrrrrRrrrk...",
    "..krrrRrrrrrrrrrrRrrrk..",
    "..krrryykrrrrrrkyyrrrk..",
    ".krrrryykrrrrrrkyyrrrrk.",
    ".krrrrywkkrrrrkkyyrrrrk.",
    ".krrrrrrrkkyykkrrrrrrrk.",
    ".krrrrrrrrkkkkrrrrrrrrk.",
    "..krrrrkkkkkkkkkkrrrrk..",
    "..krrrkwwkwwwwkwwkrrrk..",
    "...krrkkwkwwkwkkrrk.....",
    "....krrkkkkkkkkrrk......",
    "....kkrrrrrrrrrrkk......",
    "...kk.kkkrrrrkkk.kk.....",
    "..kk....kkkkkk....kk....",
    ".kk................kk...",
    "........................",
};

/* ------------------------------------------------------------------ */
/* sound (PSG)                                                         */
/* ------------------------------------------------------------------ */

#define N_A3  1546
#define N_C4  1568
#define N_D4  1590
#define N_E4  1607
#define N_F4  1616
#define N_G4  1624
#define N_A4  1632
#define N_C5  1650
#define N_D5  1661
#define N_E5  1670
#define N_F5  1674
#define N_G5  1678
#define N_A5  1682
#define N_B5  1686
#define N_C6  1690
#define N_D6  1694
#define N_E6  1698
#define N_F6  1700
#define N_G6  1702
#define N_A6  1704
#define N_C7  1708

static void snd_init(void)
{
    REG_SOUNDCNT_X = 0x80;
    REG_SOUNDCNT_L = 0xFF77;
    REG_SOUNDCNT_H = 0x0002;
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

static void noise(u8 vol, u8 shift)
{
    REG_SOUND4CNT_L = (u16)(((u16)vol << 12) | (3u << 8));
    REG_SOUND4CNT_H = (u16)(0x8000u | shift);
}

static void snd_shoot(void) { tone_ch1(N_C7, 6); noise(6, 4); }
static void snd_hit_enemy(void) { noise(9, 5); }
static void snd_hurt(void) { tone_ch1(N_A3, 10); noise(13, 6); }
static void snd_deny(void) { tone_ch2(1500, 7); }
static void snd_coin(void) { tone_ch1(N_E6, 8); }

/* 3 frames per note, 0 = rest */
static const u16 J_HIT[]     = { N_G5, N_E5 };
static const u16 J_RELIC[]   = { N_C6, N_E6, N_G6, N_C7 };
static const u16 J_PORTAL[]  = { N_C5, N_E5, N_G5, N_C6, N_E6, N_G6 };
static const u16 J_CLEAR[]   = { N_C5, N_E5, N_G5, N_C6, N_G6, N_C7, 0, N_C7 };
static const u16 J_DIE[]     = { N_G4, N_E4, N_C4, N_A3, 0, N_A3 };
static const u16 J_TITLE[]   = { N_C5, N_E5, N_G5, N_C6, 0, N_G5, N_C6 };
static const u16 J_START[]   = { N_G5, N_C6 };
static const u16 J_BOSS[]    = { N_A4, N_A4, N_C5, N_A4, N_E5, N_D5 };

static const u16 *g_jingle;
static u8 g_jingle_len, g_jingle_pos, g_jingle_t, g_jingle_rate;

static void jingle_play(const u16 *notes, int len, int rate)
{
    g_jingle = notes;
    g_jingle_len = (u8)len;
    g_jingle_pos = 0;
    g_jingle_t = 0;
    g_jingle_rate = (u8)rate;
}

static void update_sfx(void)
{
    if (!g_jingle) return;
    if (g_jingle_t == 0) {
        u16 p = g_jingle[g_jingle_pos++];
        if (p) tone_ch2(p, 13);
        else   REG_SOUND2CNT_L = 0;
        g_jingle_t = g_jingle_rate;
        if (g_jingle_pos >= g_jingle_len) g_jingle = 0;
    } else {
        g_jingle_t--;
    }
}

#define JINGLE(a, r) jingle_play(a, (int)(sizeof(a) / sizeof((a)[0])), r)

/* ------------------------------------------------------------------ */
/* persistent save (SRAM at 0x0E000000)                                */
/* ------------------------------------------------------------------ */

#define SRAM ((volatile u8*)0x0E000000)
static int g_best;

static void load_save(void)
{
    volatile u8 *s = SRAM;
    u8 c = 0xA5;
    for (int i = 0; i < 8; i++) c ^= s[i];
    if (s[0] == 'B' && s[1] == 'T' && s[2] == 'H' && s[3] == '1' && s[8] == c) {
        g_best = s[4] | (s[5] << 8) | (s[6] << 16) | (s[7] << 24);
        if (g_best < 0 || g_best > 999999) g_best = 0;
    }
}

static void save_game(void)
{
    volatile u8 *s = SRAM;
    u8 c = 0xA5;
    u8 b[8];
    b[0] = 'B'; b[1] = 'T'; b[2] = 'H'; b[3] = '1';
    b[4] = (u8)(g_best & 0xFF);
    b[5] = (u8)((g_best >> 8) & 0xFF);
    b[6] = (u8)((g_best >> 16) & 0xFF);
    b[7] = (u8)((g_best >> 24) & 0xFF);
    for (int i = 0; i < 8; i++) { s[i] = b[i]; c ^= b[i]; }
    s[8] = c;
}

/* ------------------------------------------------------------------ */
/* game state                                                          */
/* ------------------------------------------------------------------ */

enum {
    ST_TITLE = 0, ST_STORY, ST_INTRO, ST_PLAY, ST_PAUSE,
    ST_DIALOG, ST_CLEAR, ST_OVER, ST_ENDING
};

#define TL(tx, ty) ((ty) * TILE + TILE / 2)

#define MAX_DEMONS    12
#define MAX_PICKUPS   40
#define MAX_NPCS      2
#define MAX_BULLETS   10
#define MAX_FIREBALLS 28
#define MAX_PARTICLES 64

typedef struct {
    int x, y;        /* top-left world pixel of 16x16 sprite */
    int type;        /* 0 imp, 1 gunner, 2 boss */
    int hp, maxhp;
    int active;
    int hit_t;       /* white flash timer */
    int timer;       /* AI / shoot timer */
    int flash;       /* muzzle / charge timer */
    int anim;
    int ox, oy;      /* boss anchor */
} Demon;

typedef struct {
    int x, y;        /* top-left world pixel */
    int type;        /* 0 coin, 1 heart, 2 relic */
    int active;
    int seed;
} Pickup;

typedef struct {
    int x, y;
    int talked;
    int heal_t;
} Npc;

typedef struct {
    int x, y, vx, vy;
    int life;
    int active;
} Shot;

typedef struct {
    int x, y, vx, vy;
    int life;
    int col;
    int size;
} Particle;

static int g_state, g_state_t;
static int g_frame;
static int g_level;

static int g_score, g_level_start_score, g_level_frames;
static int g_hp, g_maxhp;
static int g_relics_left, g_relics_total, g_relics_got;
static int g_coins_got, g_kills;
static int g_portal_tx, g_portal_ty, g_portal_open;
static int g_boss_dead, g_boss_alive;
static int g_cam_x, g_cam_y;

static u8 g_tile[MAP_H][MAP_W];

static Demon    g_demons[MAX_DEMONS];
static int      g_ndemons;
static Pickup   g_pickups[MAX_PICKUPS];
static int      g_npickups;
static Npc      g_npcs[MAX_NPCS];
static int      g_nnpcs;
static Shot     g_bullets[MAX_BULLETS];
static Shot     g_fireballs[MAX_FIREBALLS];
static Particle g_parts[MAX_PARTICLES];

static int g_px, g_py;
static int g_dir;            /* 0 down, 1 up, 2 left, 3 right */
static int g_aim_x, g_aim_y; /* last aim vector (8-way) */
static int g_invuln, g_fire_cd, g_shoot_t, g_walk, g_moving;

static const char *const *g_dlg_lines;
static int g_dlg_count, g_dlg_page, g_dlg_npc;

static char g_banner[32];
static int g_banner_t;
static int g_story_page, g_ending_page;
static int g_clear_bonus, g_over_t, g_title_t;
static int g_flash, g_flash_col;
static int g_boss_spawn_t;

static const s8 PORTAL_X[NUM_LEVELS] = { 14, 14, 14, 14, 14, 14 };
static const s8 PORTAL_Y[NUM_LEVELS] = {  1,  1,  2,  1,  2,  1 };

static u32 g_rng = 0x1234567u;
static u32 rnd(void)
{
    g_rng ^= g_rng << 13;
    g_rng ^= g_rng >> 17;
    g_rng ^= g_rng << 5;
    return g_rng;
}

/* ------------------------------------------------------------------ */
/* map / collision helpers                                             */
/* ------------------------------------------------------------------ */

static int solid_char(char c)
{
    return c == 'D' || c == '#' || c == 'w' || c == 'T' || c == 'b' || c == 'R';
}

static int walk_char(char c)
{
    return c == '.' || c == 'g' || c == 'p' || c == 'r' || c == 'l';
}

static int entity_char(char c)
{
    return c == 'P' || c == 'N' || c == 'X' || c == 'H' || c == 'c' ||
           c == 'e' || c == 'f' || c == 'B';
}

static char infer_base(const char *const *map, int tx, int ty)
{
    static const s8 dx[8] = { 0, 0, -1, 1, -1, 1, -1, 1 };
    static const s8 dy[8] = { -1, 1, 0, 0, -1, -1, 1, 1 };
    for (int k = 0; k < 8; k++) {
        int nx = tx + dx[k], ny = ty + dy[k];
        if (nx < 0 || ny < 0 || nx >= MAP_W || ny >= MAP_H) continue;
        char c = map[ny][nx];
        if (walk_char(c)) return c;
    }
    return '.';
}

static int tile_solid(int tx, int ty)
{
    if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) return 1;
    char c = (char)g_tile[ty][tx];
    if (solid_char(c)) return 1;
    if (!g_portal_open && tx == g_portal_tx && ty == g_portal_ty) return 1;
    return 0;
}

static int box_hits(int x, int y, int w, int h)
{
    int tx1 = x >> 4, ty1 = y >> 4;
    int tx2 = (x + w - 1) >> 4, ty2 = (y + h - 1) >> 4;
    for (int ty = ty1; ty <= ty2; ty++)
        for (int tx = tx1; tx <= tx2; tx++)
            if (tile_solid(tx, ty)) return 1;
    return 0;
}

static int overlap(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

/* player hitbox: 8x9 at (px+4, py+6) */
#define PBOX_OX 4
#define PBOX_OY 6
#define PBOX_W  8
#define PBOX_H  9

/* ------------------------------------------------------------------ */
/* particles / banner                                                  */
/* ------------------------------------------------------------------ */

static void spawn_burst(int x, int y, int n, int col, int spread)
{
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < MAX_PARTICLES; i++) {
            if (g_parts[i].life > 0) continue;
            Particle *p = &g_parts[i];
            p->x = x + ((int)(rnd() % 7u) - 3);
            p->y = y + ((int)(rnd() % 7u) - 3);
            p->vx = (int)(rnd() % (u32)(spread * 2 + 1)) - spread;
            p->vy = (int)(rnd() % (u32)(spread * 2 + 1)) - spread;
            p->life = 12 + (int)(rnd() % 18u);
            p->col = col;
            p->size = (rnd() & 3u) ? 1 : 2;
            break;
        }
    }
}

static void set_banner(const char *msg)
{
    int i = 0;
    while (msg[i] && i < 31) { g_banner[i] = msg[i]; i++; }
    g_banner[i] = 0;
    g_banner_t = 120;
}

/* ------------------------------------------------------------------ */
/* level loading                                                       */
/* ------------------------------------------------------------------ */

static void cam_snap(void)
{
    int tx = g_px + 8 - 120;
    int ty = g_py + 8 - (VIEW_H / 2);
    if (tx < 0) tx = 0;
    if (tx > WORLD_W - 240) tx = WORLD_W - 240;
    if (ty < 0) ty = 0;
    if (ty > WORLD_H - VIEW_H) ty = WORLD_H - VIEW_H;
    g_cam_x = tx & ~1;
    g_cam_y = ty & ~1;
}

static void reset_shots(void)
{
    for (int i = 0; i < MAX_BULLETS; i++) g_bullets[i].active = 0;
    for (int i = 0; i < MAX_FIREBALLS; i++) g_fireballs[i].active = 0;
    for (int i = 0; i < MAX_PARTICLES; i++) g_parts[i].life = 0;
}

__attribute__((noinline)) void load_level(int idx)
{
    if (idx < 0) idx = 0;
    if (idx >= NUM_LEVELS) idx = NUM_LEVELS - 1;
    g_level = idx;
    const LevelDef *L = &LEVELS[idx];
    const char *const *map = L->map;

    g_rng = 0x9E3779B9u * (u32)(idx + 1) + 0x12345u;
    if (!g_rng) g_rng = 1;

    g_ndemons = 0;
    g_npickups = 0;
    g_nnpcs = 0;
    g_relics_total = g_relics_left = g_relics_got = 0;
    g_boss_dead = 0;
    g_boss_alive = 0;
    g_boss_spawn_t = 420;
    g_banner_t = 0;
    g_flash = 0;

    int start_x = 14 * TILE, start_y = 17 * TILE;
    char fallback = (char)(idx == 0 ? 'g' : '.');

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            char c = map[y][x];
            char base;
            if (walk_char(c) || solid_char(c)) {
                base = c;
            } else if (entity_char(c)) {
                base = infer_base(map, x, y);
                if (!walk_char(base)) base = fallback;
            } else {
                base = fallback;
            }
            g_tile[y][x] = (u8)base;

            if (entity_char(c)) {
                switch (c) {
                case 'P':
                    start_x = x * TILE; start_y = y * TILE;
                    break;
                case 'N':
                    if (g_nnpcs < MAX_NPCS) {
                        g_npcs[g_nnpcs].x = x * TILE;
                        g_npcs[g_nnpcs].y = y * TILE;
                        g_npcs[g_nnpcs].talked = 0;
                        g_npcs[g_nnpcs].heal_t = 0;
                        g_nnpcs++;
                    }
                    break;
                case 'X': case 'H': case 'c':
                    if (g_npickups < MAX_PICKUPS) {
                        Pickup *pk = &g_pickups[g_npickups++];
                        pk->x = x * TILE; pk->y = y * TILE;
                        pk->type = (c == 'X') ? 2 : (c == 'H') ? 1 : 0;
                        pk->active = 1;
                        pk->seed = x * 13 + y * 29;
                        if (c == 'X') { g_relics_total++; g_relics_left++; }
                    }
                    break;
                case 'e': case 'f': case 'B':
                    if (g_ndemons < MAX_DEMONS) {
                        Demon *d = &g_demons[g_ndemons];
                        d->x = x * TILE; d->y = y * TILE;
                        d->ox = d->x; d->oy = d->y;
                        d->type = (c == 'B') ? 2 : (c == 'f') ? 1 : 0;
                        d->hp = d->maxhp = (d->type == 2) ? 28 : (d->type == 1) ? 3 : 2;
                        d->active = 1; d->hit_t = 0;
                        d->timer = 40 + (g_ndemons * 23) % 70;
                        d->flash = 0;
                        d->anim = g_ndemons * 11;
                        if (d->type == 2) g_boss_alive = 1;
                        g_ndemons++;
                    }
                    break;
                }
            }
        }
    }

    g_portal_tx = PORTAL_X[idx];
    g_portal_ty = PORTAL_Y[idx];
    g_portal_open = 0;

    g_px = start_x; g_py = start_y;
    g_dir = 1; g_aim_x = 0; g_aim_y = -1;
    g_invuln = 70; g_fire_cd = 0; g_shoot_t = 0; g_walk = 0; g_moving = 0;
    g_maxhp = 5; g_hp = g_maxhp;
    g_coins_got = 0; g_kills = 0; g_level_frames = 0;
    g_level_start_score = g_score;

    reset_shots();
    cam_snap();
    g_state = ST_PLAY;
    g_state_t = 0;
}

/* ------------------------------------------------------------------ */
/* dialogue                                                            */
/* ------------------------------------------------------------------ */

__attribute__((noinline)) void open_dialogue(int idx)
{
    if (idx < 0 || idx >= g_nnpcs) return;
    g_dlg_npc = idx;
    g_dlg_lines = LEVELS[g_level].npc_lines;
    g_dlg_count = LEVELS[g_level].npc_line_count;
    g_dlg_page = 0;
    if (!g_npcs[idx].talked) {
        g_npcs[idx].talked = 1;
        g_score += 50;
        if (g_hp < g_maxhp) {
            g_hp++;
            set_banner("STAFF HEALED YOU! +50");
            JINGLE(J_RELIC, 4);
        } else {
            set_banner("STAFF TIP +50 POINTS");
            JINGLE(J_HIT, 4);
        }
    }
    g_npcs[idx].heal_t = 60;
    g_state = ST_DIALOG;
    g_state_t = 0;
}

static void close_dialogue(void)
{
    g_state = ST_PLAY;
    g_state_t = 0;
}

/* ------------------------------------------------------------------ */
/* sprite helpers & tile rendering                                     */
/* ------------------------------------------------------------------ */

/* Fast exact filled rect: paired 8-bit pixels per 16-bit VRAM write. */
static void sfill(int x, int y, int w, int h, u8 col)
{
    if (w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 240) w = 240 - x;
    if (y + h > 160) h = 160 - y;
    if (w <= 0 || h <= 0) return;

    const u16 pair = col | ((u16)col << 8);
    for (int r = 0; r < h; r++) {
        int xx = x, remain = w;
        if (xx & 1) { pset(xx++, y + r, col); remain--; }
        u16 *p = back() + (u32)(y + r) * 120 + (u32)(xx >> 1);
        while (remain >= 2) { *p++ = pair; xx += 2; remain -= 2; }
        if (remain) pset(xx, y + r, col);
    }
}

static void draw_tile(char t, int sx, int sy, int tx, int ty)
{
    switch (t) {
    case 'D': {
        rect(sx, sy, 16, 16, C_STONE);
        hline(sx, sy, 16, C_STONE_D);
        vline(sx, sy, 16, C_STONE_D);
        hline(sx, sy + 15, 16, C_STONE_D);
        vline(sx + 15, sy, 16, C_STONE_D);
        hline(sx + 2, sy + 2, 12, C_GRY_D);
        vline(sx + 2, sy + 2, 12, C_GRY_D);
        pset(sx + 4, sy + 4, C_STONE_L);
        pset(sx + 11, sy + 11, C_STONE_L);
        pset(sx + 7, sy + 8, C_STONE_D);
        pset(sx + 8, sy + 8, C_STONE_D);
        break;
    }
    case '#': {
        rect(sx, sy, 16, 16, C_BRICK);
        hline(sx, sy + 7, 16, C_BRICK_D);
        hline(sx, sy + 15, 16, C_BRICK_D);
        vline(sx + 7, sy, 7, C_BRICK_D);
        vline(sx + 3, sy + 8, 7, C_BRICK_D);
        vline(sx + 11, sy + 8, 7, C_BRICK_D);
        hline(sx, sy, 7, C_BRICK_L);
        hline(sx + 8, sy + 8, 7, C_BRICK_L);
        break;
    }
    case '.': {
        rect(sx, sy, 16, 16, C_GRY_D);
        vline(sx + 15, sy, 16, C_NAVY_D);
        hline(sx, sy + 15, 16, C_NAVY_D);
        pset(sx + 2, sy + 2, C_GRY);
        pset(sx + 10, sy + 9, C_GRY);
        break;
    }
    case 'g': {
        rect(sx, sy, 16, 16, C_GRASS);
        u32 h = (u32)(tx * 5 + ty * 11);
        int x1 = (int)(h % 5u) + 1, y1 = (int)((h >> 3) % 5u) + 2;
        sfill(sx + x1, sy + y1, 1, 2, C_GRASS_D);
        pset(sx + x1 + 1, sy + y1 + 1, C_GRASS_L);
        int x2 = (int)((h >> 5) % 5u) + 9, y2 = (int)((h >> 7) % 5u) + 8;
        sfill(sx + x2, sy + y2, 1, 2, C_GRASS_D);
        pset(sx + x2 + 1, sy + y2 + 1, C_GRASS_L);
        int x3 = (int)((h >> 9) % 5u) + 4, y3 = (int)((h >> 11) % 4u) + 12;
        pset(sx + x3, sy + y3, C_GRASS_D);
        pset(sx + x3 + 1, sy + y3 + 1, C_GRASS_L);
        break;
    }
    case 'p': {
        rect(sx, sy, 16, 16, C_PATH);
        hline(sx, sy + 15, 16, C_PATH_D);
        vline(sx + 15, sy, 16, C_PATH_D);
        int x1 = (int)((tx * 7 + ty * 3) % 11u) + 2;
        int y1 = (int)((tx * 3 + ty * 5) % 11u) + 2;
        pset(sx + x1, sy + y1, C_PATH_L);
        pset(sx + x1 + 1, sy + y1, C_PATH_L);
        pset(sx + (x1 + 5) % 12 + 2, sy + (y1 + 5) % 12 + 2, C_PATH_D);
        break;
    }
    case 'r': {
        rect(sx, sy, 16, 16, C_CARPET);
        sfill(sx + 7, sy + 7, 2, 2, C_CARPET_D);
        sfill(sx + 3, sy + 3, 2, 1, C_CARPET_D);
        sfill(sx + 11, sy + 3, 2, 1, C_CARPET_D);
        sfill(sx + 3, sy + 12, 2, 1, C_CARPET_D);
        sfill(sx + 11, sy + 12, 2, 1, C_CARPET_D);
        pset(sx + 7, sy + 3, C_GOLD_D);
        pset(sx + 7, sy + 12, C_GOLD_D);
        pset(sx + 3, sy + 7, C_GOLD_D);
        pset(sx + 12, sy + 7, C_GOLD_D);
        break;
    }
    case 'l': {
        rect(sx, sy, 16, 16, C_LAB);
        vline(sx + 15, sy, 16, C_LAB_D);
        hline(sx, sy + 15, 16, C_LAB_D);
        sfill(sx + 3, sy + 3, 2, 1, C_LAB_L);
        sfill(sx + 11, sy + 10, 2, 1, C_LAB_L);
        pset(sx + 8, sy + 8, C_LAB_D);
        break;
    }
    case 'w': {
        rect(sx, sy, 16, 16, C_WATER);
        int ph = ((g_frame >> 4) + tx + ty) & 3;
        hline(sx + 1 + ph, sy + 4, 5, C_WATER_L);
        hline(sx + 8 - ph, sy + 10, 5, C_WATER_L);
        hline(sx + 3, sy + 13, 4, C_WATER_D);
        pset(sx + (ph * 3) % 14 + 1, sy + 7, C_ICE);
        break;
    }
    case 'T': {
        rect(sx, sy, 16, 16, C_GRASS);
        sfill(sx + 6, sy + 10, 4, 5, C_WOOD_D);
        sfill(sx + 6, sy + 10, 2, 5, C_WOOD);
        rect(sx + 2, sy + 2, 12, 9, C_LEAF_D);
        rect(sx + 1, sy + 3, 14, 7, C_LEAF);
        rect(sx + 4, sy + 1, 8, 11, C_LEAF);
        sfill(sx + 5, sy + 2, 5, 3, C_LEAF_L);
        pset(sx + 3, sy + 6, C_LEAF_L);
        pset(sx + 11, sy + 5, C_LEAF_L);
        pset(sx + 9, sy + 9, C_LEAF_D);
        pset(sx + 6, sy + 8, C_LEAF_D);
        break;
    }
    case 'b': {
        rect(sx, sy, 16, 16, C_LAB);
        vline(sx + 15, sy, 16, C_LAB_D);
        hline(sx, sy + 15, 16, C_LAB_D);
        rect(sx + 1, sy + 3, 14, 10, C_WOOD_D);
        rect(sx + 2, sy + 4, 12, 7, C_WOOD);
        sfill(sx + 3, sy + 5, 5, 2, C_WOOD_L);
        sfill(sx + 9, sy + 5, 3, 4, ((tx + ty) & 1) ? C_BLUE_L : C_RED_L);
        sfill(sx + 10, sy + 6, 1, 2, C_WHT);
        hline(sx + 2, sy + 12, 12, C_WOOD_D);
        pset(sx + 2, sy + 14, C_WOOD_D);
        pset(sx + 13, sy + 14, C_WOOD_D);
        break;
    }
    case 'R': {
        static const u8 bc[6] = { C_RED, C_BLUE_L, C_GREEN_L, C_GOLD, C_PINK, C_ICE };
        rect(sx, sy, 16, 16, C_WOOD_D);
        rect(sx + 1, sy + 1, 14, 14, C_WOOD);
        rect(sx + 2, sy + 2, 12, 5, C_GRY_D);
        rect(sx + 2, sy + 9, 12, 5, C_GRY_D);
        for (int i = 0; i < 6; i++) {
            int bx = sx + 2 + i * 2;
            int h1 = (int)((tx * 3 + ty * 5 + i * 7) % 3u);
            sfill(bx, sy + 3 + h1, 2, 4 - h1, bc[(i + tx + ty) % 6]);
            int h2 = (int)((tx * 5 + ty * 3 + i * 11) % 3u);
            sfill(bx, sy + 10 + h2, 2, 4 - h2, bc[(i + tx * 2 + ty + 3) % 6]);
        }
        hline(sx + 2, sy + 8, 12, C_WOOD_L);
        break;
    }
    default:
        rect(sx, sy, 16, 16, C_GRY_D);
        break;
    }
}

static void draw_world_tiles(void)
{
    int tx0 = g_cam_x >> 4, ty0 = g_cam_y >> 4;
    int tx1 = (g_cam_x + 239) >> 4, ty1 = (g_cam_y + VIEW_H - 1) >> 4;
    for (int ty = ty0; ty <= ty1; ty++) {
        for (int tx = tx0; tx <= tx1; tx++) {
            int sx = tx * TILE - g_cam_x;
            int sy = ty * TILE - g_cam_y + VIEW_Y;
            if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) {
                rect(sx, sy, 16, 16, C_BLK);
                continue;
            }
            draw_tile((char)g_tile[ty][tx], sx, sy, tx, ty);
        }
    }
}

/* ------------------------------------------------------------------ */
/* character & entity sprites                                          */
/* ------------------------------------------------------------------ */

static const u8 NPC_COAT[6]   = { C_GREEN, C_PINK,  C_RED,   C_BLUE,  C_TEAL,  C_PURPLE };
static const u8 NPC_COAT_D[6] = { C_GREEN_D, C_RED_D, C_RED_D, C_BLUE_D, C_TEAL_D, C_PURPLE_D };
static const u8 NPC_COAT_L[6] = { C_GREEN_L, C_RED_L, C_RED_L, C_BLUE_L, C_ICE, C_PURPLE_L };

static void draw_shadow(int sx, int sy)
{
    sfill(sx + 3, sy + 14, 10, 1, C_SHADOW);
    sfill(sx + 4, sy + 13, 8, 1, C_SHADOW);
}

static void draw_hero(int sx, int sy)
{
    int step = g_moving ? ((g_walk >> 3) & 1) : 0;
    int dir = g_dir;

    draw_shadow(sx, sy);
    /* boots */
    sfill(sx + 4, sy + 13 + step, 3, 2, C_NAVY_D);
    sfill(sx + 9, sy + 13 + (1 - step), 3, 2, C_NAVY_D);
    /* arms */
    sfill(sx + 1, sy + 7, 2, 4, C_BLUE_D);
    sfill(sx + 1, sy + 11, 2, 2, C_SKIN);
    sfill(sx + 13, sy + 7, 2, 4, C_BLUE_D);
    sfill(sx + 13, sy + 11, 2, 2, C_SKIN);
    /* jacket */
    sfill(sx + 3, sy + 6, 10, 7, C_BLUE);
    sfill(sx + 11, sy + 6, 2, 7, C_BLUE_D);
    sfill(sx + 4, sy + 6, 2, 4, C_BLUE_L);
    sfill(sx + 4, sy + 11, 8, 1, C_GOLD_D);
    sfill(sx + 7, sy + 6, 2, 5, C_BLUE_L);
    /* head */
    if (dir == 1) {                 /* facing up (back) */
        sfill(sx + 4, sy + 1, 8, 8, C_HAIR);
        sfill(sx + 5, sy + 2, 3, 2, C_NAVY_L);
        sfill(sx + 4, sy, 8, 3, C_GREEN);
        sfill(sx + 5, sy, 3, 1, C_GREEN_L);
        sfill(sx + 4, sy + 3, 8, 1, C_GREEN_D);
    } else if (dir == 2) {          /* facing left */
        sfill(sx + 7, sy + 1, 6, 8, C_HAIR);
        sfill(sx + 3, sy + 3, 5, 5, C_SKIN);
        sfill(sx + 4, sy + 4, 2, 1, C_HAIR);
        sfill(sx + 3, sy + 8, 4, 1, C_SKIN_D);
        sfill(sx + 4, sy, 8, 3, C_GREEN);
        sfill(sx + 5, sy, 3, 1, C_GREEN_L);
        sfill(sx + 1, sy + 2, 4, 1, C_GREEN_D);
    } else if (dir == 3) {          /* facing right */
        sfill(sx + 3, sy + 1, 6, 8, C_HAIR);
        sfill(sx + 8, sy + 3, 5, 5, C_SKIN);
        sfill(sx + 10, sy + 4, 2, 1, C_HAIR);
        sfill(sx + 9, sy + 8, 4, 1, C_SKIN_D);
        sfill(sx + 4, sy, 8, 3, C_GREEN);
        sfill(sx + 5, sy, 3, 1, C_GREEN_L);
        sfill(sx + 11, sy + 2, 4, 1, C_GREEN_D);
    } else {                        /* facing down */
        sfill(sx + 3, sy + 1, 10, 8, C_HAIR);
        sfill(sx + 4, sy + 4, 8, 4, C_SKIN);
        sfill(sx + 5, sy + 5, 2, 1, C_HAIR);
        sfill(sx + 9, sy + 5, 2, 1, C_HAIR);
        sfill(sx + 6, sy + 8, 4, 1, C_SKIN_D);
        sfill(sx + 4, sy, 8, 3, C_GREEN);
        sfill(sx + 5, sy, 3, 1, C_GREEN_L);
        sfill(sx + 4, sy + 3, 8, 1, C_GREEN_D);
        sfill(sx + 3, sy + 2, 1, 5, C_HAIR);
        sfill(sx + 12, sy + 2, 1, 5, C_HAIR);
    }
    /* relic gun held toward the aim direction */
    {
        int gx = sx + 8 + g_aim_x * 4;
        int gy = sy + 8 + g_aim_y * 4;
        sfill(gx - 1, gy - 1, 3, 3, C_GRY_L);
        sfill(gx - 1 + g_aim_x * 2, gy - 1 + g_aim_y * 2, 2, 2, C_GRY);
        sfill(gx - 1 + g_aim_x, gy - 1 + g_aim_y, 1, 1, C_GOLD);
        if (g_shoot_t > 0) {
            int mx = sx + 8 + g_aim_x * 7;
            int my = sy + 8 + g_aim_y * 7;
            sfill(mx - 1, my - 1, 3, 3, C_YEL);
            sfill(mx, my, 1, 1, C_WHT);
        }
    }
}

static void draw_heart_icon(int cx, int cy, int full)
{
    u8 main = full ? C_RED : C_GRY_D;
    u8 hi = full ? C_RED_L : C_GRY;
    sfill(cx - 4, cy - 2, 3, 2, main);
    sfill(cx + 1, cy - 2, 3, 2, main);
    sfill(cx - 4, cy - 1, 8, 3, main);
    sfill(cx - 3, cy + 2, 6, 1, main);
    sfill(cx - 2, cy + 3, 4, 1, main);
    sfill(cx - 1, cy + 4, 2, 1, main);
    if (full) {
        sfill(cx - 2, cy - 1, 2, 2, hi);
        pset(cx - 3, cy - 1, C_WHT);
        pset(cx - 1, cy + 1, C_RED_D);
    }
}

static void draw_npc(int sx, int sy, int kind, int talking, int npc_idx)
{
    u8 coat = NPC_COAT[kind];
    u8 cd = NPC_COAT_D[kind];
    u8 cl = NPC_COAT_L[kind];
    u8 hair = (kind == 2) ? C_GRY : C_HAIR;
    int bob = ((g_frame >> 4) + kind) & 1;

    draw_shadow(sx, sy);
    sfill(sx + 4, sy + 13, 3, 2, C_NAVY_D);
    sfill(sx + 9, sy + 13, 3, 2, C_NAVY_D);
    sfill(sx + 1, sy + 7, 2, 4, cd);
    sfill(sx + 1, sy + 11, 2, 2, C_SKIN);
    sfill(sx + 13, sy + 7, 2, 4, cd);
    sfill(sx + 13, sy + 11, 2, 2, C_SKIN);
    sfill(sx + 3, sy + 6, 10, 7, coat);
    sfill(sx + 10, sy + 6, 3, 7, cd);
    sfill(sx + 4, sy + 6, 2, 4, cl);
    sfill(sx + 4, sy + 11, 8, 1, C_GOLD);
    sfill(sx + 3, sy + 1, 10, 8, hair);
    sfill(sx + 4, sy + 3, 8, 5, C_SKIN);
    sfill(sx + 3, sy + 2, 1, 6, hair);
    sfill(sx + 12, sy + 2, 1, 6, hair);
    sfill(sx + 5, sy + 4, 2, 1, C_HAIR);
    sfill(sx + 9, sy + 4, 2, 1, C_HAIR);
    sfill(sx + 6, sy + 8, 4, 1, C_SKIN_D);

    switch (kind) {
    case 0:     /* guard: olive uniform + cap */
        sfill(sx + 4, sy, 8, 3, C_GREEN_D);
        sfill(sx + 4, sy + 3, 8, 1, C_NAVY_D);
        pset(sx + 8, sy + 1, C_GOLD);
        sfill(sx + 4, sy + 7, 2, 1, C_GOLD);
        break;
    case 1:     /* teacher: red bindi + veil */
        pset(sx + 8, sy + 3, C_RED);
        sfill(sx + 13, sy + 2, 2, 7, C_RED);
        sfill(sx + 12, sy + 1, 2, 2, C_RED_L);
        break;
    case 2:     /* professor: grey hair + moustache */
        sfill(sx + 6, sy + 7, 4, 1, C_GRY_L);
        sfill(sx + 7, sy + 6, 2, 1, C_GRY_L);
        break;
    case 3:     /* librarian: glasses */
        sfill(sx + 4, sy + 4, 3, 2, C_ICE);
        sfill(sx + 9, sy + 4, 3, 2, C_ICE);
        sfill(sx + 5, sy + 4, 1, 1, C_HAIR);
        sfill(sx + 10, sy + 4, 1, 1, C_HAIR);
        break;
    case 4:     /* scientist: goggles + lab pocket */
        sfill(sx + 4, sy + 2, 3, 2, C_ICE);
        sfill(sx + 9, sy + 2, 3, 2, C_ICE);
        sfill(sx + 5, sy + 2, 1, 1, C_TEAL);
        sfill(sx + 10, sy + 2, 1, 1, C_TEAL);
        sfill(sx + 10, sy + 8, 2, 2, C_WHT);
        break;
    case 5:     /* campus chief: purple robe + gold hat */
        sfill(sx + 4, sy, 8, 3, C_PURPLE_D);
        sfill(sx + 4, sy + 2, 8, 1, C_GOLD);
        pset(sx + 8, sy + 1, C_GOLD_L);
        sfill(sx + 7, sy + 6, 2, 7, C_GOLD_D);
        sfill(sx + 6, sy + 8, 4, 1, C_GOLD);
        break;
    }

    if (!talking) {
        if (!g_npcs[npc_idx].talked) {
            int by = sy - 11 + bob;
            sfill(sx + 3, by, 10, 9, C_WHT);
            sfill(sx + 4, by - 1, 8, 1, C_WHT);
            sfill(sx + 4, by + 9, 8, 1, C_WHT);
            sfill(sx + 7, by + 9, 2, 2, C_WHT);
            text_px(sx + 6, by + 2, C_BLK, "!");
        }
    }
    if (g_npcs[npc_idx].heal_t > 0) {
        draw_heart_icon(sx + 8, sy - 7, 1);
    }
}

static void draw_imp(int sx, int sy, const Demon *d)
{
    draw_shadow(sx, sy);
    int frame = ((g_frame + d->anim * 7) >> 4) & 1;
    if (d->timer > 0 && d->timer < 18) frame = 0;
    const char *const *m = frame ? IMP_B : IMP_A;
    draw_cmap(sx, sy, m, 16, 16);
    if (d->hit_t > 0) {
        for (int r = 0; r < 16; r++)
            for (int c = 0; c < 16; c++) {
                char ch = m[r][c];
                if (ch != '.' && ch && ((r + c + g_frame) & 1)) pset(sx + c, sy + r, C_WHT);
            }
    }
    /* charge glow before a lunge */
    if (d->flash > 10) {
        int k = (20 - d->flash) / 3;
        if (k < 0) k = 0;
        if (k > 4) k = 4;
        sfill(sx + 6 - k / 2, sy - 2, 4 + (k & ~1), 2, C_FIRE);
        pset(sx + 7, sy - 1, C_YEL);
    }
}

static void draw_gunner(int sx, int sy, const Demon *d)
{
    draw_shadow(sx, sy);
    draw_cmap(sx, sy, GUNNER_MAP, 16, 16);
    if (d->hit_t > 0) {
        for (int r = 0; r < 16; r++)
            for (int c = 0; c < 16; c++) {
                char ch = GUNNER_MAP[r][c];
                if (ch != '.' && ch && ((r + c + g_frame) & 1)) pset(sx + c, sy + r, C_WHT);
            }
    }
    /* floating fire orb above hand */
    int bob = ((g_frame >> 3) + d->anim) & 1;
    sfill(sx + 12, sy + 2 + bob, 3, 3, d->timer < 24 ? C_YEL : C_FIRE);
    pset(sx + 13, sy + 3 + bob, C_WHT);
}

static void draw_boss(int sx, int sy, const Demon *d)
{
    int bob = ((g_frame >> 4) & 1);
    int phase2 = (d->hp * 2 <= d->maxhp);
    /* aura */
    int ar = 15 + ((g_frame >> 2) & 1);
    sfill(sx + 12 - ar / 2, sy + 12 - ar / 2, ar, ar, phase2 ? C_RED_D : C_PURPLE_D);
    sfill(sx + 12 - ar / 2 + 1, sy + 12 - ar / 2 + 1, ar - 2, ar - 2, C_PURPLE);
    /* shadow */
    sfill(sx + 4, sy + 23 + bob, 16, 1, C_SHADOW);
    draw_cmap(sx, sy + bob, BOSS_MAP, 24, 24);
    if (phase2) {
        /* flaming crown flicker */
        for (int i = 0; i < 4; i++) {
            int fx = sx + 6 + i * 4;
            int fy = sy - 4 + bob - ((g_frame >> 3) + i) % 2;
            sfill(fx, fy, 2, 3, C_FIRE);
            pset(fx, fy - 1, C_YEL);
        }
    }
    if (d->hit_t > 0) {
        for (int r = 0; r < 24; r++)
            for (int c = 0; c < 24; c++) {
                char ch = BOSS_MAP[r][c];
                if (ch != '.' && ch && ((r + c + g_frame) & 1)) pset(sx + c, sy + bob + r, C_WHT);
            }
    }
}

static void draw_pickup(int sx, int sy, const Pickup *pk)
{
    int cx = sx + 8;
    if (pk->type == 0) {
        /* coin */
        static const s8 cw[8] = { 8, 6, 4, 2, 2, 4, 6, 8 };
        int ph = ((g_frame >> 3) + pk->seed) & 7;
        int w = cw[ph];
        int cy = sy + 8 + ((((g_frame >> 4) + pk->seed) & 1) ? 0 : 1);
        draw_shadow(sx, sy);
        if (w >= 8) {
            sfill(cx - 5, cy - 4, 10, 8, C_GOLD_D);
            sfill(cx - 4, cy - 3, 8, 6, C_GOLD);
            sfill(cx - 2, cy - 2, 2, 4, C_GOLD_L);
            pset(cx - 3, cy - 2, C_WHT);
        } else if (w >= 4) {
            sfill(cx - w / 2, cy - 4, w + 2, 8, C_GOLD_D);
            sfill(cx - w / 2 + 1, cy - 3, w, 6, C_GOLD);
            if (w >= 6) sfill(cx - 1, cy - 2, 1, 4, C_GOLD_L);
            else pset(cx, cy - 2, C_GOLD_L);
        } else {
            sfill(cx - 1, cy - 4, 2, 8, C_GOLD_D);
            sfill(cx - 1, cy - 3, 2, 6, C_GOLD);
            pset(cx, cy - 2, C_GOLD_L);
        }
        if (((g_frame >> 2) + pk->seed) % 13 == 0) pset(cx + 5, cy - 5, C_WHT);
    } else if (pk->type == 1) {
        /* heart */
        int cy = sy + 6 + ((((g_frame >> 4) + pk->seed) & 1) ? 0 : 1);
        draw_shadow(sx, sy);
        sfill(cx - 5, cy - 3, 11, 8, C_WHT);
        sfill(cx - 6, cy - 1, 13, 4, C_WHT);
        sfill(cx - 4, cy + 4, 9, 1, C_WHT);
        sfill(cx - 2, cy + 5, 5, 1, C_WHT);
        draw_heart_icon(cx, cy, 1);
    } else {
        /* relic: glowing golden diamond */
        int bob = (((g_frame >> 4) + pk->seed) & 1) ? 0 : 1;
        int cy = sy + 7 + bob;
        draw_shadow(sx, sy);
        /* halo */
        static const s8 hw[9] = { 1, 3, 5, 7, 9, 7, 5, 3, 1 };
        for (int r = 0; r < 9; r++)
            sfill(cx - hw[r] - 1, cy - 5 + r, hw[r] * 2 + 3, 1, C_GOLD_D);
        for (int r = 0; r < 9; r++)
            sfill(cx - hw[r], cy - 5 + r, hw[r] * 2 + 1, 1, C_GOLD);
        for (int r = 0; r < 5; r++)
            sfill(cx - 3 + r / 2, cy - 4 + r, 4 - r, 1, C_GOLD_L);
        sfill(cx - 1, cy - 2, 2, 4, C_WHT);
        pset(cx + 2, cy + 1, C_GOLD_D);
        pset(cx + 3, cy + 2, C_GOLD_D);
        /* rotating sparkles */
        static const s8 spx[4] = { -10, 6, 10, 0 };
        static const s8 spy[4] = { 0, -9, 0, 9 };
        int ph = ((g_frame >> 3) + pk->seed) & 3;
        for (int k = 0; k < 4; k++) {
            int q = (ph + k) & 3;
            if (k & 1) pset(cx + spx[q], cy + spy[q], C_GOLD_L);
            else {
                pset(cx + spx[q], cy + spy[q], C_GOLD_L);
                pset(cx + spx[q] + 1, cy + spy[q], C_YEL);
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* portal, world scene, HUD                                            */
/* ------------------------------------------------------------------ */

static const s8 DIR_X[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
static const s8 DIR_Y[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };

static void draw_portal(void)
{
    int sx = g_portal_tx * TILE - g_cam_x;
    int sy = g_portal_ty * TILE - g_cam_y + VIEW_Y;
    if (sx < -16 || sx >= 240 || sy < 0 || sy >= 160) return;
    if (!g_portal_open) {
        sfill(sx + 1, sy + 1, 14, 14, C_PURPLE_D);
        sfill(sx + 2, sy + 2, 12, 12, C_NAVY_D);
        int ph = (g_frame >> 4) & 7;
        for (int k = 0; k < 8; k++) {
            int q = (k + ph) & 7;
            int px = sx + 8 + DIR_X[q] * (2 + (k & 3));
            int py = sy + 8 + DIR_Y[q] * (2 + (k & 3));
            pset(px, py, (k & 1) ? C_PURPLE : C_PURPLE_L);
        }
        /* padlock */
        sfill(sx + 5, sy + 7, 6, 5, C_GOLD_D);
        sfill(sx + 6, sy + 8, 4, 3, C_GOLD);
        sfill(sx + 6, sy + 4, 1, 4, C_GRY_L);
        sfill(sx + 9, sy + 4, 1, 4, C_GRY_L);
        sfill(sx + 7, sy + 4, 2, 1, C_GRY_L);
        pset(sx + 8, sy + 9, C_BLK);
        pset(sx + 8, sy + 10, C_BLK);
    } else {
        int pulse = (g_frame >> 3) & 3;
        sfill(sx, sy, 16, 16, C_NAVY_D);
        sfill(sx + 1, sy + 1, 14, 14, (pulse & 1) ? C_GOLD : C_GOLD_D);
        sfill(sx + 2, sy + 2, 12, 12, C_PURPLE_D);
        sfill(sx + 3, sy + 3, 10, 10, C_BLUE);
        sfill(sx + 4, sy + 4, 8, 8, (pulse & 1) ? C_BLUE_L : C_PURPLE_L);
        sfill(sx + 5, sy + 5, 6, 6, C_BLUE_L);
        sfill(sx + 6, sy + 6, 4, 4, (pulse & 2) ? C_ICE : C_WHT);
        int ph = (g_frame >> 2) & 7;
        for (int k = 0; k < 8; k++) {
            int q = (k * 3 + ph) & 7;
            pset(sx + 8 + DIR_X[q] * 5, sy + 8 + DIR_Y[q] * 5, C_GOLD_L);
            if (k & 1) pset(sx + 8 + DIR_X[q] * 7, sy + 8 + DIR_Y[q] * 7, (q & 1) ? C_WHT : C_GOLD_L);
        }
    }
}

static void draw_world_entities(void)
{
    draw_portal();
    for (int i = 0; i < g_npickups; i++) {
        Pickup *pk = &g_pickups[i];
        if (!pk->active) continue;
        int sx = pk->x - g_cam_x, sy = pk->y - g_cam_y + VIEW_Y;
        if (sx < -20 || sx > 244 || sy < VIEW_Y - 24 || sy > 170) continue;
        draw_pickup(sx, sy, pk);
    }
    for (int i = 0; i < g_nnpcs; i++) {
        int sx = g_npcs[i].x - g_cam_x, sy = g_npcs[i].y - g_cam_y + VIEW_Y;
        if (sx < -20 || sx > 244 || sy < -14 || sy > 170) continue;
        draw_npc(sx, sy, g_level, 0, i);
    }
    for (int i = 0; i < g_ndemons; i++) {
        Demon *d = &g_demons[i];
        if (!d->active) continue;
        int sx = d->x - g_cam_x, sy = d->y - g_cam_y + VIEW_Y;
        if (d->type == 2) { sx -= 4; sy -= 4; }
        if (sx < -32 || sx > 256 || sy < VIEW_Y - 36 || sy > 184) continue;
        if (d->type == 0) draw_imp(sx, sy, d);
        else if (d->type == 1) draw_gunner(sx, sy, d);
        else draw_boss(sx, sy, d);
    }
    /* player blinks while invulnerable */
    if (!(g_invuln > 0 && ((g_frame >> 2) & 1))) {
        draw_hero(g_px - g_cam_x, g_py - g_cam_y + VIEW_Y);
    }
    for (int i = 0; i < MAX_BULLETS; i++) {
        Shot *b = &g_bullets[i];
        if (!b->active) continue;
        int bx = b->x - g_cam_x, by = b->y - g_cam_y + VIEW_Y;
        pset(bx - b->vx, by - b->vy, C_GOLD_D);
        pset(bx - b->vx * 2, by - b->vy * 2, C_GOLD_D);
        sfill(bx - 1, by - 1, 3, 3, C_GOLD);
        pset(bx, by, C_WHT);
        pset(bx - 1, by - 1, C_GOLD_L);
    }
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        Shot *b = &g_fireballs[i];
        if (!b->active) continue;
        int bx = b->x - g_cam_x, by = b->y - g_cam_y + VIEW_Y;
        pset(bx - b->vx, by - b->vy, C_FIRE_D);
        pset(bx - b->vx * 2, by - b->vy * 2, C_FIRE_D);
        sfill(bx - 3, by - 3, 6, 6, C_FIRE_D);
        sfill(bx - 2, by - 2, 4, 4, C_FIRE);
        sfill(bx - 1, by - 1, 2, 2, C_YEL);
        pset(bx, by, (g_frame & 1) ? C_WHT : C_ORANGE);
    }
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &g_parts[i];
        if (p->life <= 0) continue;
        int px = p->x - g_cam_x, py = p->y - g_cam_y + VIEW_Y;
        if (p->size >= 2) sfill(px - 1, py - 1, 2, 2, p->col);
        else pset(px, py, p->col);
    }
}

static void draw_hud(void)
{
    char b[24];
    char *p;
    rect(0, 0, 240, VIEW_Y, C_NAVY_D);
    hline(0, VIEW_Y - 1, 240, C_GOLD_D);
    for (int i = 0; i < g_maxhp && i < 5; i++)
        draw_heart_icon(8 + i * 10, 6, i < g_hp);
    p = b; p = app_num(p, g_level + 1); *p++ = '/'; p = app_num(p, NUM_LEVELS); *p = 0;
    text_px(59, 4, C_GRY_L, b);
    p = b; p = app_str(p, "RELIC "); p = app_num(p, g_relics_got); *p++ = '/'; p = app_num(p, g_relics_total); *p = 0;
    text_px(84, 4, C_GOLD_L, b);
    p = b; p = app_str(p, "SCORE "); p = app_num(p, g_score); *p = 0;
    text_px_right(236, 4, C_WHT, b);
}

static void draw_bossbar(void)
{
    Demon *boss = 0;
    for (int i = 0; i < g_ndemons; i++)
        if (g_demons[i].active && g_demons[i].type == 2) { boss = &g_demons[i]; break; }
    if (!boss) return;
    panel(46, 14, 148, 12, C_NAVY_D, C_RED_D);
    text_px(52, 18, C_RED_L, "DEMON KING");
    rect(100, 18, 88, 4, C_RED_D);
    int w = (boss->hp * 88) / boss->maxhp;
    w &= ~1;
    if (w < 2 && boss->hp > 0) w = 2;
    if (w > 0) {
        rect(100, 18, w, 4, C_RED);
        hline(100, 18, w, C_RED_L);
    }
}

static void draw_banner(void)
{
    if (g_banner_t <= 0) return;
    int w = (str_len(g_banner) * 4 + 13) & ~1;
    int x = ((240 - w) >> 1) & ~1;
    if (w > 232) { w = 232; x = 4; }
    panel(x, 28, w, 14, C_NAVY_D, C_GOLD_D);
    text_px(x + 7, 32, C_GOLD_L, g_banner);
}

static void draw_world_scene(void)
{
    /* The tile pass paints the complete gameplay viewport; avoid a costly
       full-screen clear before repainting it. */
    draw_world_tiles();
    draw_world_entities();
    draw_hud();
    draw_bossbar();
    draw_banner();
}

/* ------------------------------------------------------------------ */
/* decorative campus background                                        */
/* ------------------------------------------------------------------ */

static void draw_circle(int cx, int cy, int r, u8 col)
{
    for (int dy = -r; dy <= r; dy++) {
        int w = 0;
        while ((w + 1) * (w + 1) + dy * dy <= r * r) w++;
        hline(cx - w, cy + dy, 2 * w + 1, col);
    }
}

static void draw_campus_bg(void)
{
    rect(0, 0, 240, 160, C_NAVY_D);
    rect(0, 26, 240, 26, C_NAVY);
    rect(0, 52, 240, 30, C_NAVY_L);
    rect(0, 82, 240, 36, C_NAVY_L);

    /* stars */
    for (int i = 0; i < 46; i++) {
        int x = (i * 73 + 17) % 240;
        int y = (i * 37 + 5) % 74;
        u8 c = (i % 3 == 0) ? C_WHT : (i % 3 == 1) ? C_GOLD_L : C_GRY_L;
        if (((g_frame >> 3) + i) % 11 == 0) c = C_GRY;
        pset(x, y, c);
        if (i % 9 == 0) {
            pset(x + 1, y, c); pset(x - 1, y, c);
            pset(x, y + 1, c); pset(x, y - 1, c);
        }
    }

    /* moon */
    draw_circle(205, 20, 11, C_GOLD);
    draw_circle(207, 18, 9, C_GOLD_L);
    draw_circle(202, 23, 2, C_GOLD_D);
    draw_circle(209, 25, 1, C_GOLD_D);
    draw_circle(206, 14, 1, C_GOLD_D);

    /* distant hills */
    for (int x = 0; x < 240; x += 4) {
        int h = 6 + (int)((x * 7 + 3) % 7);
        rect(x, 86 - h, 4, h, C_LEAF_D);
    }

    /* trees behind building */
    draw_circle(8, 98, 14, C_LEAF_D);
    draw_circle(8, 95, 9, C_LEAF);
    draw_circle(234, 98, 14, C_LEAF_D);
    draw_circle(234, 95, 9, C_LEAF);

    /* --- campus building --- */
    rect(102, 54, 36, 8, C_STONE);
    rect(110, 50, 20, 4, C_STONE);
    rect(116, 48, 8, 2, C_STONE_L);
    rect(26, 62, 188, 6, C_STONE_L);
    rect(30, 68, 180, 48, C_STONE);
    rect(10, 86, 20, 30, C_STONE);
    rect(8, 82, 24, 4, C_STONE_L);
    rect(210, 86, 20, 30, C_STONE);
    rect(208, 82, 24, 4, C_STONE_L);
    /* facade shading */
    hline(30, 68, 180, C_STONE_D);
    vline(30, 68, 48, C_STONE_D);
    vline(209, 68, 48, C_STONE_L);
    hline(30, 115, 180, C_STONE_D);

    /* clock */
    draw_circle(120, 59, 6, C_GOLD_D);
    draw_circle(120, 59, 5, C_GOLD);
    vline(120, 55, 5, C_NAVY_D);
    hline(120, 59, 4, C_NAVY_D);
    pset(120, 59, C_GOLD_L);

    /* windows */
    for (int row = 0; row < 2; row++) {
        int wy = row ? 94 : 74;
        for (int i = 0; i < 12; i++) {
            if (row && (i == 5 || i == 6)) continue;
            int wx = 38 + i * 14;
            int lit = ((i * 7 + row * 3 + 2) % 5) != 0;
            rect(wx, wy, 6, 8, lit ? C_GOLD : C_NAVY_D);
            hline(wx, wy, 6, lit ? C_GOLD_L : C_NAVY_L);
            vline(wx, wy, 8, C_STONE_D);
            if (lit) {
                pset(wx + 2, wy + 3, C_GOLD_D);
                pset(wx + 4, wy + 5, C_GOLD_D);
                hline(wx + 1, wy + 7, 4, C_GOLD_D);
            } else {
                pset(wx + 3, wy + 2, C_NAVY_L);
            }
        }
    }
    /* central entrance */
    rect(106, 92, 28, 4, C_STONE_L);
    rect(110, 96, 20, 20, C_NAVY_D);
    rect(112, 98, 16, 18, C_GOLD_D);
    rect(115, 101, 10, 15, C_GOLD);
    hline(115, 101, 10, C_GOLD_L);
    vline(120, 101, 15, C_GOLD_D);
    pset(119, 111, C_NAVY_D);
    pset(122, 111, C_NAVY_D);
    rect(104, 116, 32, 2, C_STONE_L);
    rect(100, 118, 40, 2, C_STONE);

    /* lawn, path, campus gate */
    rect(0, 118, 240, 42, C_GRASS_D);
    hline(0, 118, 240, C_GRASS);
    rect(104, 120, 32, 40, C_PATH_D);
    rect(108, 120, 24, 40, C_PATH);
    for (int y = 128; y < 160; y += 8) hline(108, y, 24, C_PATH_D);
    vline(108, 120, 40, C_PATH_D);
    vline(131, 120, 40, C_PATH_D);

    for (int i = 0; i < 26; i++) {
        int gx = (i * 53 + 11) % 236 + 2;
        int gy = 124 + (int)((i * 29 + 7) % 30);
        if (gx > 96 && gx < 150) continue;
        pset(gx, gy, C_GRASS_L);
        pset(gx + 1, gy + 1, C_GRASS);
        pset(gx, gy + 1, C_GRASS);
    }
    /* gate pillars */
    rect(90, 126, 12, 26, C_STONE);
    rect(88, 122, 16, 5, C_STONE_L);
    vline(90, 126, 26, C_STONE_L);
    vline(101, 126, 26, C_STONE_D);
    rect(138, 126, 12, 26, C_STONE);
    rect(136, 122, 16, 5, C_STONE_L);
    vline(138, 126, 26, C_STONE_L);
    vline(149, 126, 26, C_STONE_D);

    /* torches on gate pillars */
    for (int k = 0; k < 2; k++) {
        int tx = k ? 143 : 95;
        int fl = (int)((g_frame >> 2) + k) & 1;
        sfill(tx, 116 - fl, 4, 6, C_FIRE);
        sfill(tx + 1, 117 - fl, 2, 4, C_YEL);
        pset(tx + 1, 114 - fl, C_GOLD_L);
        pset(tx + 2, 113 - fl, C_ORANGE);
    }
    /* foreground tree canopies */
    draw_circle(6, 116, 10, C_LEAF_D);
    draw_circle(6, 114, 6, C_LEAF);
    draw_circle(234, 116, 10, C_LEAF_D);
    draw_circle(234, 114, 6, C_LEAF);
}

/* ------------------------------------------------------------------ */
/* title / story / intro screens                                       */
/* ------------------------------------------------------------------ */

static void draw_title(void)
{
    int sd = g_dir, sax = g_aim_x, say = g_aim_y;
    int sm = g_moving, sst = g_shoot_t, sw = g_walk;
    int bob = (g_frame >> 4) & 1;

    /* logo */
    text_big_c(8, 4, C_GOLD, C_CARPET_D, C_BLK, "BIRENDRA");
    text_big_c(31, 2, C_GOLD_L, C_CARPET_D, C_BLK, "TREASURE HUNT");
    text_sh_c(45, 1, C_WHT, C_BLK, "DEMONS OF THE CAMPUS");
    /* small flanking ornaments */
    sfill(14, 46, 4, 3, C_GOLD); sfill(16, 44, 3, 3, C_GOLD_L); sfill(220, 46, 4, 3, C_GOLD);
    sfill(220, 44, 3, 3, C_GOLD_L);

    /* hero on the path */
    g_dir = 3; g_aim_x = 1; g_aim_y = 0; g_moving = 0; g_shoot_t = 0; g_walk = 0;
    draw_shadow(28, 134);
    draw_hero(28, 134);
    g_dir = sd; g_aim_x = sax; g_aim_y = say;
    g_moving = sm; g_shoot_t = sst; g_walk = sw;

    /* demons lurking on the right */
    draw_shadow(196, 136 + bob);
    draw_cmap(196, 136 + bob, IMP_A, 16, 16);
    draw_shadow(212, 128 + (1 - bob));
    draw_cmap(212, 128 + (1 - bob), IMP_A, 16, 16);
    /* glowing relic on the left */
    {
        static const s8 hw[9] = { 1, 3, 5, 7, 9, 7, 5, 3, 1 };
        int cx = 62, cy = 140 - bob;
        for (int r = 0; r < 9; r++) sfill(cx - hw[r], cy - 5 + r, hw[r] * 2 + 1, 1, C_GOLD);
        for (int r = 0; r < 5; r++) sfill(cx - 3 + r / 2, cy - 4 + r, 4 - r, 1, C_GOLD_L);
        sfill(cx - 1, cy - 2, 2, 4, C_WHT);
        pset(cx - 9, cy, C_GOLD_L); pset(cx + 9, cy - 4, C_GOLD_L);
        pset(cx + 6, cy + 7, C_GOLD_L); pset(cx - 6, cy - 7, C_GOLD_L);
    }

    /* prompt + credits */
    if (!((g_frame >> 5) & 1)) text_big_c(118, 2, C_WHT, C_BLK, C_NAVY_D, "PRESS START");
    text_px_c(144, C_WHT, "MADE BY HEMANT BHATTARAI");
    text_px_c(152, C_GOLD_L, "GITHUB.COM/HEMANTABHATTARAI5I");
}

static const char *const STORY_TXT[3] = {
    "BIRENDRA MULTIPLE CAMPUS IS A CONSTITUENT CAMPUS OF TRIBHUVAN UNIVERSITY IN BHARATPUR, CHITWAN, NEPAL.\n"
    "\n"
    "IT BEGAN IN 2022 BS AT CHITWAN HIGH SCHOOL WITH ONLY 14 STUDENTS IN THE NIGHT SHIFT. TODAY IT SPREADS OVER 19 BIGHAS WITH 17 DEPARTMENTS.",
    "TONIGHT, DEMONS INVADED THE CAMPUS AND STOLE ITS SACRED TREASURE! THEY HID THREE RELICS IN EACH OF SIX ZONES AND SEALED THE PORTALS.\n"
    "\n"
    "AS A BRAVE STUDENT, TAKE THE RELIC GUN. TALK TO STAFF FOR CLUES AND HEALING, SHOOT THE DEMONS, AND RECOVER EVERY RELIC TO OPEN THE WAY.",
    "ZONES: MAIN GATE, CHITWAN HIGH SCHOOL, ACADEMIC BLOCK, CENTRAL LIBRARY, SCIENCE LAB AND BIRENDRA BHAWAN - LAIR OF THE DEMON KING.\n"
    "\n"
    "CONTROLS: D-PAD MOVE   A SHOOT   B TALK   START PAUSE\n"
    "HOLD A TO AUTO-FIRE. TALK TO EVERY STAFF MEMBER YOU MEET!"
};

static void draw_story(void)
{
    char b[16];
    draw_campus_bg();
    panel(10, 8, 220, 144, C_NAVY_D, C_GOLD);
    text_sh_c(16, 2, C_GOLD, C_BLK, "THE STORY");
    hline(30, 31, 180, C_GOLD_D);
    text_wrap(20, 38, 50, 9, C_WHT, STORY_TXT[g_story_page]);
    char *p = b;
    p = app_str(p, "PAGE "); p = app_num(p, g_story_page + 1); *p++ = '/'; p = app_num(p, 3); *p = 0;
    text_px(20, 136, C_GRY_L, b);
    if (!((g_frame >> 4) & 1)) {
        text_px_right(220, 136, C_GOLD_L, g_story_page >= 2 ? "[A] BEGIN ADVENTURE" : "[A] NEXT PAGE");
    }
    text_px_right(220, 126, C_GRY_L, "[B] BACK TO TITLE");
}

static void draw_intro(void)
{
    const LevelDef *L = &LEVELS[g_level];
    char b[24];
    char *p;
    draw_campus_bg();
    panel(12, 18, 216, 132, C_NAVY_D, C_GOLD);
    p = b; p = app_str(p, "ZONE "); p = app_num(p, g_level + 1); p = app_str(p, " OF "); p = app_num(p, NUM_LEVELS); *p = 0;
    text_sh_c(26, 1, C_GOLD_L, C_BLK, b);
    text_sh_c(38, 2, C_WHT, C_BLK, L->name);
    text_px_c(56, C_GOLD_L, L->tagline);
    hline(28, 66, 184, C_GOLD_D);
    text_px(28, 72, C_GOLD, "MISSION");
    text_px(28, 84, C_WHT, L->hint1);
    text_px(28, 95, C_WHT, L->hint2);
    text_px(28, 106, C_GOLD_L, "STAFF ON SITE:");
    text_px(112, 106, C_WHT, L->npc_name);
    text_px_c(118, C_GRY_L, "D-PAD MOVE   A SHOOT   B TALK   START PAUSE");
    if (!((g_frame >> 4) & 1)) text_px_c(130, C_YEL, "PRESS A TO ENTER");
}

/* ------------------------------------------------------------------ */
/* pause / dialogue / clear / game over / ending overlays              */
/* ------------------------------------------------------------------ */

static void draw_pause(void)
{
    char b[48];
    char *p;
    panel(44, 30, 152, 100, C_NAVY_D, C_GOLD);
    text_sh_c(38, 2, C_GOLD, C_BLK, "PAUSED");
    p = b; p = app_str(p, "ZONE "); p = app_num(p, g_level + 1);
    p = app_str(p, ": "); p = app_str(p, LEVELS[g_level].name); *p = 0;
    text_px_c(56, C_WHT, b);
    hline(54, 64, 132, C_GOLD_D);
    text_px_c(72, C_WHT, "D-PAD: MOVE");
    text_px_c(82, C_WHT, "A: SHOOT (HOLD TO AUTO-FIRE)");
    text_px_c(92, C_WHT, "B: TALK TO STAFF");
    text_px_c(102, C_WHT, "START: RESUME");
    p = b; p = app_str(p, "SCORE "); p = app_num(p, g_score);
    p = app_str(p, "  BEST "); p = app_num(p, g_best); *p = 0;
    text_px_c(114, C_GOLD_L, b);
}

static void draw_dialogue(void)
{
    const LevelDef *L = &LEVELS[g_level];
    int pages = (g_dlg_count + 2) / 3;
    char b[10];
    char *p;
    panel(4, 92, 232, 64, C_NAVY_D, C_GOLD);
    text_px(12, 98, C_GOLD_L, L->npc_name);
    p = b; p = app_num(p, g_dlg_page + 1); *p++ = '/'; p = app_num(p, pages); *p = 0;
    text_px_right(228, 98, C_GRY_L, b);
    hline(10, 107, 220, C_GOLD_D);
    for (int i = 0; i < 3; i++) {
        int li = g_dlg_page * 3 + i;
        if (li >= g_dlg_count) break;
        text_px(12, 111 + i * 10, C_WHT, g_dlg_lines[li]);
    }
    if (!((g_frame >> 4) & 1)) {
        text_px_right(228, 144, C_YEL, g_dlg_page >= pages - 1 ? "[A] CLOSE" : "[A] NEXT");
    }
}

static void draw_clear(void)
{
    char b[56];
    char *p;
    panel(24, 24, 192, 112, C_NAVY_D, C_GOLD);
    text_sh_c(32, 2, C_GOLD, C_BLK, "ZONE CLEAR!");
    text_px_c(52, C_WHT, LEVELS[g_level].name);
    hline(40, 61, 160, C_GOLD_D);
    p = b; p = app_str(p, "ZONE BONUS  +"); p = app_num(p, g_clear_bonus); *p = 0;
    text_px_c(66, C_GOLD_L, b);
    p = b; p = app_str(p, "RELICS "); p = app_num(p, g_relics_got); *p++ = '/'; p = app_num(p, g_relics_total);
    p = app_str(p, "   DEMONS "); p = app_num(p, g_kills); *p = 0;
    text_px_c(78, C_WHT, b);
    int secs = g_level_frames / 60;
    p = b; p = app_str(p, "COINS "); p = app_num(p, g_coins_got);
    p = app_str(p, "   TIME "); p = app_num(p, secs); *p++ = 'S'; *p = 0;
    text_px_c(89, C_WHT, b);
    p = b; p = app_str(p, "SCORE "); p = app_num(p, g_score);
    p = app_str(p, "   BEST "); p = app_num(p, g_best); *p = 0;
    text_px_c(100, C_GOLD_L, b);
    if (!((g_frame >> 4) & 1))
        text_px_c(114, C_YEL, g_level + 1 >= NUM_LEVELS ? "PRESS A TO FINISH" : "PRESS A FOR NEXT ZONE");
}

static void draw_over(void)
{
    char b[48];
    char *p;
    panel(38, 40, 164, 84, C_NAVY_D, C_RED_D);
    text_sh_c(47, 2, C_RED_L, C_BLK, "DEFEATED!");
    text_px_c(66, C_WHT, "THE DEMONS WON THIS ROUND.");
    p = b; p = app_str(p, "SCORE "); p = app_num(p, g_score);
    p = app_str(p, "  BEST "); p = app_num(p, g_best); *p = 0;
    text_px_c(78, C_GOLD_L, b);
    if (!((g_frame >> 4) & 1)) text_px_c(94, C_YEL, "[A] RETRY ZONE");
    text_px_c(106, C_WHT, "[B] TITLE");
}

static const char *const ENDING_TXT[3] = {
    "THE DEMON KING IS DEFEATED! THE TREASURE OF BIRENDRA MULTIPLE CAMPUS IS SAFE, AND THE CAMPUS SHINES AGAIN.\n"
    "\n"
    "THE DEMONS FLED INTO THE NIGHT. THE STAFF AND STUDENTS THANK YOU, BRAVE HERO!",
    "ABOUT BIRENDRA MULTIPLE CAMPUS: FOUNDED IN 2022 BS AS BIRENDRA INTERMEDIATE ARTS COLLEGE, IT BEGAN AT CHITWAN HIGH SCHOOL WITH 14 STUDENTS IN THE NIGHT SHIFT. INAUGURATED AT ITS PRESENT SITE IN 2034 BS.\n"
    "\n"
    "IT IS A CONSTITUENT CAMPUS OF TRIBHUVAN UNIVERSITY IN BHARATPUR, CHITWAN, NEPAL.",
    "TODAY THE CAMPUS SPREADS OVER 19 BIGHAS AND HAS 17 DEPARTMENTS OFFERING 24 BACHELOR AND 8 MASTER PROGRAMS IN SCIENCE, MANAGEMENT AND HUMANITIES.\n"
    "\n"
    "NEWER COURSES INCLUDE MICROBIOLOGY, GEOLOGY, M.SC. CHEMISTRY AND M.A. SOCIOLOGY AND ANTHROPOLOGY."
};

static void draw_ending(void)
{
    char b[64];
    char *p;
    draw_campus_bg();
    panel(10, 8, 220, 144, C_NAVY_D, C_GOLD);
    if (g_ending_page < 3) {
        text_sh_c(14, 2, C_GOLD, C_BLK, g_ending_page == 0 ? "VICTORY!" : "CAMPUS FACTS");
        hline(28, 29, 184, C_GOLD_D);
        text_wrap(20, 36, 49, 9, C_WHT, ENDING_TXT[g_ending_page]);
    } else {
        text_sh_c(14, 2, C_GOLD, C_BLK, "QUEST COMPLETE");
        hline(28, 29, 184, C_GOLD_D);
        int y = 42;
        p = b; p = app_str(p, "FINAL SCORE: "); p = app_num(p, g_score); *p = 0;
        text_px_c(y, C_GOLD_L, b); y += 12;
        p = b; p = app_str(p, "BEST SCORE: "); p = app_num(p, g_best); *p = 0;
        text_px_c(y, C_GOLD_L, b); y += 18;
        text_px_c(y, C_WHT, "THANK YOU FOR PLAYING!"); y += 16;
        text_px_c(y, C_WHT, "MADE BY HEMANT BHATTARAI"); y += 11;
        text_px_c(y, C_GOLD_L, "GITHUB.COM/HEMANTABHATTARAI5I"); y += 12;
        text_px_c(y, C_GRY_L, "A HOMEBREW GAME BOY ADVANCE ADVENTURE");
        sfill(112, 122, 4, 3, C_GOLD); sfill(113, 121, 2, 5, C_GOLD_L);
        sfill(124, 122, 4, 3, C_GOLD); sfill(125, 121, 2, 5, C_GOLD_L);
    }
    p = b; p = app_str(p, "PAGE "); p = app_num(p, g_ending_page + 1);
    *p++ = '/'; p = app_num(p, 4); *p = 0;
    text_px(20, 138, C_GRY_L, b);
    if (!((g_frame >> 4) & 1))
        text_px_right(220, 138, C_GOLD_L, g_ending_page >= 3 ? "[A] TITLE" : "[A] NEXT");
}

static void draw(void)
{
    if (g_flash > 0) {
        clear_page(back(), (u8)g_flash_col);
        g_flash--;
        return;
    }
    switch (g_state) {
    case ST_TITLE:
        draw_campus_bg();
        draw_title();
        break;
    case ST_STORY:
        draw_story();
        break;
    case ST_INTRO:
        draw_intro();
        break;
    case ST_PLAY:
        draw_world_scene();
        break;
    case ST_PAUSE:
        draw_world_scene();
        draw_pause();
        break;
    case ST_DIALOG:
        draw_world_scene();
        draw_dialogue();
        break;
    case ST_CLEAR:
        draw_world_scene();
        draw_clear();
        break;
    case ST_OVER:
        draw_world_scene();
        draw_over();
        break;
    case ST_ENDING:
        draw_ending();
        break;
    default:
        clear_page(back(), C_NAVY_D);
        break;
    }
}

/* ------------------------------------------------------------------ */
/* gameplay logic                                                      */
/* ------------------------------------------------------------------ */

static int g_keys, g_prev, g_pressed;

static int iabs(int v) { return v < 0 ? -v : v; }

static void add_score(int n)
{
    g_score += n;
    if (g_score > g_best) g_best = g_score;
}

/* move an entity box in 1px steps up to |dx|,|dy|; stops at solid tiles */
static int try_move(int *x, int *y, int dx, int dy, int ox, int oy,
                    int bw, int bh, int ignore)
{
    int moved = 0;
    if (dx) {
        int s = dx > 0 ? 1 : -1;
        int n = iabs(dx);
        while (n > 0) {
            int nx = *x + s;
            if (ignore || !box_hits(nx + ox, *y + oy, bw, bh)) {
                *x = nx;
                n--;
                moved = 1;
            } else break;
        }
    }
    if (dy) {
        int s = dy > 0 ? 1 : -1;
        int n = iabs(dy);
        while (n > 0) {
            int ny = *y + s;
            if (ignore || !box_hits(*x + ox, ny + oy, bw, bh)) {
                *y = ny;
                n--;
                moved = 1;
            } else break;
        }
    }
    return moved;
}

__attribute__((noinline)) void damage_player(int dmg)
{
    if (g_state != ST_PLAY || g_invuln > 0) return;
    g_hp -= dmg;
    g_invuln = 80;
    snd_hurt();
    spawn_burst(g_px + 8, g_py + 8, 10, C_RED, 3);
    if (g_hp <= 0) {
        g_hp = 0;
        g_state = ST_OVER;
        g_state_t = 0;
        g_over_t = 0;
        if (g_score > g_best) g_best = g_score;
        save_game();
        JINGLE(J_DIE, 9);
    }
}

__attribute__((noinline)) void player_shoot(void)
{
    if (g_fire_cd > 0) return;
    int slot = -1;
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!g_bullets[i].active) { slot = i; break; }
    }
    if (slot < 0) {
        slot = 0;
        for (int i = 1; i < MAX_BULLETS; i++)
            if (g_bullets[i].life < g_bullets[slot].life) slot = i;
    }
    int ax = g_aim_x, ay = g_aim_y;
    if (!ax && !ay) { ax = 0; ay = 1; }
    Shot *b = &g_bullets[slot];
    if (ax && ay) { b->vx = ax * 3; b->vy = ay * 3; }
    else { b->vx = ax * 4; b->vy = ay * 4; }
    /* Keep the muzzle inside the hero's front edge so point-blank shots
       still start within an overlapping enemy's hitbox. */
    b->x = g_px + 8 + ax * 4;
    b->y = g_py + 8 + ay * 4;
    b->life = 48;
    b->active = 1;
    g_fire_cd = 9;
    g_shoot_t = 4;
    snd_shoot();
}

static void spawn_fireball(int x, int y, int tx, int ty, int speed)
{
    int slot = -1;
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        if (!g_fireballs[i].active) { slot = i; break; }
    }
    if (slot < 0) return;
    int dx = tx - x, dy = ty - y;
    int ax = iabs(dx), ay = iabs(dy);
    int vx = 0, vy = 0;
    if (ax == 0 && ay == 0) {
        vy = speed;
    } else if (ax >= ay * 2) {
        vx = dx > 0 ? speed : -speed;
    } else if (ay >= ax * 2) {
        vy = dy > 0 ? speed : -speed;
    } else {
        int d = (speed * 3 + 2) / 4;
        if (d < 1) d = 1;
        vx = dx > 0 ? d : -d;
        vy = dy > 0 ? d : -d;
    }
    Shot *f = &g_fireballs[slot];
    f->x = x; f->y = y;
    f->vx = vx; f->vy = vy;
    f->life = 360;
    f->active = 1;
}

static void check_portal(void)
{
    if (g_portal_open) return;
    if (g_relics_left > 0) return;
    if (g_level == NUM_LEVELS - 1 && !g_boss_dead) return;
    g_portal_open = 1;
    set_banner("PORTAL OPENED!");
    JINGLE(J_PORTAL, 4);
    int cx = g_portal_tx * TILE + 8, cy = g_portal_ty * TILE + 8;
    spawn_burst(cx, cy, 18, C_GOLD_L, 4);
    spawn_burst(cx, cy, 12, C_ICE, 5);
}

__attribute__((noinline)) void damage_demon(Demon *d, int dmg)
{
    if (!d->active) return;
    d->hp -= dmg;
    d->hit_t = 5;
    add_score(5);
    snd_hit_enemy();
    if (d->hp > 0) return;

    d->hp = 0;
    d->active = 0;
    g_kills++;
    if (d->type == 2) {
        g_boss_dead = 1;
        add_score(2000);
        spawn_burst(d->x + 8, d->y + 8, 28, C_FIRE, 6);
        spawn_burst(d->x + 8, d->y + 8, 18, C_GOLD_L, 5);
        spawn_burst(d->x + 8, d->y + 8, 14, C_PURPLE_L, 6);
        g_flash = 8;
        g_flash_col = C_WHT;
        set_banner("DEMON KING DEFEATED!");
        JINGLE(J_BOSS, 6);
        check_portal();
        save_game();
    } else if (d->type == 1) {
        add_score(200);
        spawn_burst(d->x + 8, d->y + 8, 14, C_PURPLE_L, 4);
        spawn_burst(d->x + 8, d->y + 8, 8, C_FIRE, 3);
    } else {
        add_score(100);
        spawn_burst(d->x + 8, d->y + 8, 10, C_PURPLE_L, 4);
        spawn_burst(d->x + 8, d->y + 8, 5, C_RED, 3);
    }
}

__attribute__((noinline)) void complete_level(void)
{
    g_clear_bonus = 300 + g_hp * 80;
    add_score(g_clear_bonus);
    if (g_score > g_best) g_best = g_score;
    save_game();
    g_state = ST_CLEAR;
    g_state_t = 0;
        g_flash = 3;
        g_flash_col = C_WHT;
    JINGLE(J_CLEAR, 5);
}

static void collect_pickup(Pickup *pk)
{
    if (pk->type == 0) {
        pk->active = 0;
        g_coins_got++;
        add_score(25);
        snd_coin();
        spawn_burst(pk->x + 8, pk->y + 8, 5, C_GOLD_L, 2);
    } else if (pk->type == 1) {
        if (g_hp >= g_maxhp) return;
        pk->active = 0;
        g_hp++;
        spawn_burst(pk->x + 8, pk->y + 8, 8, C_RED_L, 2);
        spawn_burst(pk->x + 8, pk->y + 8, 4, C_WHT, 2);
        set_banner("HEART! +1 HP");
        JINGLE(J_HIT, 4);
    } else {
        pk->active = 0;
        if (g_relics_left > 0) g_relics_left--;
        g_relics_got++;
        add_score(250);
        spawn_burst(pk->x + 8, pk->y + 8, 18, C_GOLD_L, 4);
        spawn_burst(pk->x + 8, pk->y + 8, 8, C_WHT, 3);
        JINGLE(J_RELIC, 4);
        char b[32];
        char *p = b;
        p = app_str(p, "RELIC FOUND! ");
        p = app_num(p, g_relics_got); *p++ = '/';
        p = app_num(p, g_relics_total); *p = 0;
        set_banner(b);
        if (g_relics_left <= 0) {
            if (g_level == NUM_LEVELS - 1 && !g_boss_dead) {
                set_banner("DEFEAT THE DEMON KING!");
            } else {
                check_portal();
            }
        }
    }
}

static void update_bullets(void)
{
    for (int i = 0; i < MAX_BULLETS; i++) {
        Shot *b = &g_bullets[i];
        if (!b->active) continue;
        b->x += b->vx;
        b->y += b->vy;
        b->life--;
        int hit = 0;
        if (b->life <= 0) hit = 1;
        else if (tile_solid(b->x >> 4, b->y >> 4)) hit = 1;
        else if (b->x < 0 || b->y < 0 || b->x >= WORLD_W || b->y >= WORLD_H) hit = 1;
        if (!hit) {
            /* Sweep every pixel between the old and new positions. This also
               lets shots hit a demon that has reached the player's muzzle,
               instead of skipping through it between frames. */
            int x0 = b->x - b->vx, y0 = b->y - b->vy;
            int steps = iabs(b->vx);
            if (iabs(b->vy) > steps) steps = iabs(b->vy);
            if (steps < 1) steps = 1;
            for (int j = 0; j < g_ndemons; j++) {
                Demon *d = &g_demons[j];
                if (!d->active) continue;
                int ex = d->x + (d->type == 2 ? -2 : 3);
                int ey = d->y + (d->type == 2 ? -2 : 3);
                int ew = (d->type == 2) ? 20 : 10;
                int eh = (d->type == 2) ? 20 : 11;
                for (int k = 0; k <= steps; k++) {
                    int sx = x0 + b->vx * k / steps;
                    int sy = y0 + b->vy * k / steps;
                    if (sx >= ex && sx < ex + ew && sy >= ey && sy < ey + eh) {
                        damage_demon(d, 1);
                        hit = 1;
                        break;
                    }
                }
                if (hit) break;
            }
        }
        if (hit) {
            spawn_burst(b->x, b->y, 4, C_GOLD_L, 2);
            b->active = 0;
        }
    }
}

static void update_demons(void)
{
    for (int i = 0; i < g_ndemons; i++) {
        Demon *d = &g_demons[i];
        if (!d->active) continue;
        if (d->hit_t > 0) d->hit_t--;
        if (d->flash > 0) d->flash--;
        if (d->timer > 0) d->timer--;

        int pxc = g_px + 8, pyc = g_py + 8;
        int dx = pxc - (d->x + 8);
        int dy = pyc - (d->y + 8);
        int adx = iabs(dx), ady = iabs(dy);
        int sx = (dx > 0) - (dx < 0);
        int sy = (dy > 0) - (dy < 0);

        if (d->type == 0) {
            /* Imps pursue, spit fireballs on a cooldown, and only dodge when
               close enough to overlap the hero. They stay threatening while
               leaving room for the player to shoot back. */
            if (adx < 180 && ady < 160) {
                if (d->timer == 0) {
                    d->timer = 104 + (d->anim % 27);
                    d->flash = 14;
                    if (adx < 150 && ady < 120) {
                        spawn_fireball(d->x + 8, d->y + 8, pxc, pyc, 2);
                        tone_ch2(1200, 5);
                    }
                }
                int sp;
                if (d->flash > 0) sp = 2;
                else sp = (((g_frame + d->anim) & 1) == 0) ? 2 : 1;
                int mx = sx, my = sy;
                if (adx < 18 && ady < 18) {
                    /* Deterministic escape direction for exact overlap. */
                    if (!mx && !my) mx = (i & 1) ? 1 : -1;
                    mx = -mx; my = -my;
                    sp = 2;
                }
                try_move(&d->x, &d->y, mx * sp, my * sp, 5, 6, 6, 9, 0);
            }
            if (g_invuln <= 0 && overlap(g_px + 4, g_py + 6, 8, 9,
                                         d->x + 3, d->y + 3, 10, 12)) {
                damage_player(1);
                if (g_state == ST_PLAY)
                    try_move(&g_px, &g_py, -sx * 12, -sy * 12, 4, 6, 8, 9, 0);
                return;
            }
        } else if (d->type == 1) {
            /* gunner: keeps distance, strafes and shoots fireballs */
            if (adx < 220 && ady < 180) {
                int mx = 0, my = 0;
                if (adx + ady < 60) {
                    mx = -sx; my = -sy;
                    if (!mx && !my) mx = (i & 1) ? 1 : -1;
                } else if (adx + ady > 120) {
                    mx = sx; my = sy;
                } else {
                    my = (((g_frame + d->anim) >> 4) & 1) ? 1 : -1;
                    if (adx < 14) mx = -sx;
                }
                try_move(&d->x, &d->y, mx, my, 5, 6, 6, 9, 0);
                if (d->timer == 0 && adx < 180 && ady < 150) {
                    spawn_fireball(d->x + 8, d->y + 8, pxc, pyc, 2);
                    d->timer = 92 + (d->anim % 23);
                    d->flash = 10;
                }
            }
            if (g_invuln <= 0 && overlap(g_px + 4, g_py + 6, 8, 9,
                                         d->x + 3, d->y + 3, 10, 12)) {
                damage_player(1);
                if (g_state == ST_PLAY)
                    try_move(&g_px, &g_py, -sx * 12, -sy * 12, 4, 6, 8, 9, 0);
                return;
            }
        } else {
            /* boss: Demon King hovers in the grand hall and fires spreads */
            int tx = d->ox + 24;
            int ty = d->oy - 12;
            int ph = (g_frame + d->anim) >> 6;
            tx += (ph & 1) ? 28 : -28;
            ty += ((ph >> 1) & 1) ? 10 : -4;
            if (tx < 196) tx = 196;
            if (tx > 264) tx = 264;
            if (ty < 24) ty = 24;
            if (ty > 70) ty = 70;
            d->x += (tx > d->x) - (tx < d->x);
            d->y += (ty > d->y) - (ty < d->y);

            int phase2 = (d->hp * 2 <= d->maxhp);
            if (d->timer == 0) {
                spawn_fireball(d->x + 8, d->y + 8, pxc, pyc, 2);
                spawn_fireball(d->x + 8, d->y + 8, pxc + 70, pyc - 30, 2);
                spawn_fireball(d->x + 8, d->y + 8, pxc - 70, pyc + 30, 2);
                if (phase2) {
                    spawn_fireball(d->x + 8, d->y + 8, pxc - 30, pyc - 70, 2);
                    spawn_fireball(d->x + 8, d->y + 8, pxc + 30, pyc + 70, 2);
                }
                d->timer = phase2 ? 66 : 92;
                d->flash = 10;
                tone_ch1(N_A3, 7);
            }
            if (g_invuln <= 0 && overlap(g_px + 4, g_py + 6, 8, 9,
                                         d->x - 2, d->y - 2, 20, 20)) {
                damage_player(2);
                if (g_state == ST_PLAY)
                    try_move(&g_px, &g_py, -sx * 14, -sy * 14, 4, 6, 8, 9, 0);
                return;
            }
        }
    }

    /* boss summons imp minions periodically */
    Demon *boss = 0;
    for (int i = 0; i < g_ndemons; i++)
        if (g_demons[i].active && g_demons[i].type == 2) { boss = &g_demons[i]; break; }
    if (boss) {
        if (g_boss_spawn_t > 0) g_boss_spawn_t--;
        if (g_boss_spawn_t == 0) {
            g_boss_spawn_t = 420;
            int alive = 0;
            for (int i = 0; i < g_ndemons; i++) if (g_demons[i].active) alive++;
            if (alive < 7) {
                for (int i = 0; i < g_ndemons; i++) {
                    Demon *d = &g_demons[i];
                    if (d->active) continue;
                    int nx = boss->x + ((rnd() & 1u) ? 30 : -26);
                    int ny = boss->y + 34;
                    if (nx < 32) nx = 32;
                    if (nx > WORLD_W - 48) nx = WORLD_W - 48;
                    if (ny > WORLD_H - 48) ny = WORLD_H - 48;
                    if (box_hits(nx + 5, ny + 6, 6, 9)) break;
                    d->x = nx; d->y = ny; d->ox = nx; d->oy = ny;
                    d->type = 0; d->hp = d->maxhp = 2; d->active = 1;
                    d->hit_t = 0; d->timer = 55; d->flash = 18; d->anim = i * 11;
                    spawn_burst(nx + 8, ny + 8, 8, C_PURPLE_L, 3);
                    break;
                }
            }
        }
    }
}

static void update_fireballs(void)
{
    for (int i = 0; i < MAX_FIREBALLS; i++) {
        Shot *f = &g_fireballs[i];
        if (!f->active) continue;
        f->x += f->vx;
        f->y += f->vy;
        f->life--;
        int dead = 0;
        if (f->life <= 0) dead = 1;
        else if (f->x < 0 || f->y < 0 || f->x >= WORLD_W || f->y >= WORLD_H) dead = 1;
        else if (tile_solid(f->x >> 4, f->y >> 4)) dead = 1;
        if (!dead && g_state == ST_PLAY && g_invuln <= 0) {
            if (f->x >= g_px + 3 && f->x < g_px + 13 &&
                f->y >= g_py + 4 && f->y < g_py + 16) {
                dead = 1;
                spawn_burst(f->x, f->y, 6, C_ORANGE, 2);
                damage_player(1);
            }
        }
        if (dead) {
            f->active = 0;
            spawn_burst(f->x, f->y, 2, C_FIRE, 1);
        }
    }
}

static void update_pickups(void)
{
    int cx = g_px + 8, cy = g_py + 8;
    for (int i = 0; i < g_npickups; i++) {
        Pickup *pk = &g_pickups[i];
        if (!pk->active) continue;
        if (iabs(cx - (pk->x + 8)) <= 12 && iabs(cy - (pk->y + 8)) <= 12) {
            collect_pickup(pk);
            if (g_state != ST_PLAY) return;
        }
    }
}

static void update_particles(void)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &g_parts[i];
        if (p->life <= 0) continue;
        p->x += p->vx;
        p->y += p->vy;
        p->life--;
    }
}

static void update_camera(void)
{
    int tx = g_px + 8 - 120;
    int ty = g_py + 8 - (VIEW_H / 2);
    if (tx < 0) tx = 0;
    if (tx > WORLD_W - 240) tx = WORLD_W - 240;
    if (ty < 0) ty = 0;
    if (ty > WORLD_H - VIEW_H) ty = WORLD_H - VIEW_H;
    g_cam_x += (tx - g_cam_x) >> 2;
    g_cam_y += (ty - g_cam_y) >> 2;
    if (g_cam_x < 0) g_cam_x = 0;
    if (g_cam_x > WORLD_W - 240) g_cam_x = WORLD_W - 240;
    if (g_cam_y < 0) g_cam_y = 0;
    if (g_cam_y > WORLD_H - VIEW_H) g_cam_y = WORLD_H - VIEW_H;
    g_cam_x &= ~1;
    g_cam_y &= ~1;
}

__attribute__((noinline)) void to_title(void)
{
    g_state = ST_TITLE;
    g_state_t = 0;
    g_title_t = 0;
    g_score = 0;
    g_hp = g_maxhp;
    g_story_page = 0;
    g_ending_page = 0;
    g_level = 0;
    g_banner_t = 0;
    g_flash = 0;
    g_portal_open = 0;
    g_invuln = 0;
    reset_shots();
    JINGLE(J_TITLE, 9);
}

static void update_title(void)
{
    g_state_t++;
    if (g_pressed & (KEY_START | KEY_A)) {
        g_story_page = 0;
        g_state = ST_STORY;
        g_state_t = 0;
        tone_ch2(N_C6, 8);
    }
}

static void update_story(void)
{
    g_state_t++;
    if (g_pressed & KEY_B) { to_title(); return; }
    if (g_pressed & KEY_A) {
        if (g_story_page < 2) {
            g_story_page++;
            tone_ch2(N_C6, 8);
        } else {
            g_score = 0;
            g_hp = g_maxhp;
            load_level(0);
            g_state = ST_INTRO;
            g_state_t = 0;
            tone_ch2(N_G5, 9);
        }
    }
}

static void update_intro(void)
{
    g_state_t++;
    if ((g_pressed & (KEY_A | KEY_START)) || g_state_t > 900) {
        g_state = ST_PLAY;
        g_state_t = 0;
        JINGLE(J_START, 5);
    }
}

static void update_pause(void)
{
    g_state_t++;
    if (g_pressed & KEY_START) {
        g_state = ST_PLAY;
        g_state_t = 0;
        tone_ch2(N_C6, 8);
    }
}

static void update_dialog(void)
{
    g_state_t++;
    int pages = (g_dlg_count + 2) / 3;
    if (g_pressed & KEY_B) { close_dialogue(); return; }
    if (g_pressed & KEY_A) {
        if (g_dlg_page + 1 < pages) {
            g_dlg_page++;
            tone_ch2(N_C6, 8);
        } else {
            close_dialogue();
        }
    }
}

static void update_clear(void)
{
    g_state_t++;
    if (g_state_t > 20 && (g_pressed & KEY_A)) {
        if (g_level + 1 >= NUM_LEVELS) {
            g_ending_page = 0;
            g_state = ST_ENDING;
            g_state_t = 0;
            JINGLE(J_TITLE, 9);
        } else {
            int next = g_level + 1;
            load_level(next);
            g_state = ST_INTRO;
            g_state_t = 0;
            tone_ch2(N_G5, 9);
        }
    }
}

static void update_over(void)
{
    g_state_t++;
    if (g_state_t > 24 && (g_pressed & KEY_A)) {
        g_score = g_level_start_score;
        load_level(g_level);
    } else if (g_state_t > 24 && (g_pressed & KEY_B)) {
        to_title();
    }
}

static void update_ending(void)
{
    g_state_t++;
    if (g_pressed & KEY_B) { to_title(); return; }
    if (g_pressed & KEY_A) {
        if (g_ending_page < 3) {
            g_ending_page++;
            tone_ch2(N_C6, 8);
        } else {
            to_title();
        }
    }
}

static void update_play(void)
{
    g_level_frames++;
    if (g_invuln > 0) g_invuln--;
    if (g_fire_cd > 0) g_fire_cd--;
    if (g_shoot_t > 0) g_shoot_t--;
    if (g_banner_t > 0) g_banner_t--;
    for (int i = 0; i < g_nnpcs; i++)
        if (g_npcs[i].heal_t > 0) g_npcs[i].heal_t--;

    if (g_pressed & KEY_START) {
        g_state = ST_PAUSE;
        g_state_t = 0;
        snd_deny();
        return;
    }
    if (g_pressed & KEY_B) {
        int cx = g_px + 8, cy = g_py + 8;
        for (int i = 0; i < g_nnpcs; i++) {
            if (iabs(cx - (g_npcs[i].x + 8)) < 24 &&
                iabs(cy - (g_npcs[i].y + 8)) < 24) {
                open_dialogue(i);
                return;
            }
        }
    }

    int dx = 0, dy = 0;
    if (g_keys & KEY_LEFT) dx = -2;
    if (g_keys & KEY_RIGHT) dx = 2;
    if (g_keys & KEY_UP) dy = -2;
    if (g_keys & KEY_DOWN) dy = 2;
    if (dx || dy) {
        g_aim_x = (dx > 0) - (dx < 0);
        g_aim_y = (dy > 0) - (dy < 0);
        if (dx && !dy) g_dir = dx > 0 ? 3 : 2;
        else if (dy && !dx) g_dir = dy > 0 ? 0 : 1;
        else g_dir = dx < 0 ? 2 : 3;
        if (dx) {
            int nx = g_px + dx;
            if (nx < 0) nx = 0;
            if (nx > WORLD_W - 16) nx = WORLD_W - 16;
            dx = nx - g_px;
        }
        if (dy) {
            int ny = g_py + dy;
            if (ny < 0) ny = 0;
            if (ny > WORLD_H - 16) ny = WORLD_H - 16;
            dy = ny - g_py;
        }
        try_move(&g_px, &g_py, dx, dy, PBOX_OX, PBOX_OY, PBOX_W, PBOX_H, 0);
        g_moving = 1;
        g_walk++;
    } else {
        g_moving = 0;
        g_walk = 0;
    }

    if ((g_keys & KEY_A) && g_fire_cd <= 0) player_shoot();

    update_camera();
    update_bullets();
    if (g_state != ST_PLAY) return;
    update_demons();
    if (g_state != ST_PLAY) return;
    update_fireballs();
    if (g_state != ST_PLAY) return;
    update_pickups();
    if (g_state != ST_PLAY) return;
    update_particles();

    if (g_portal_open) {
        int tx = (g_px + 8) >> 4;
        int ty = (g_py + 8) >> 4;
        if (tx == g_portal_tx && ty == g_portal_ty) complete_level();
    }
}

static void update(void)
{
    g_frame++;
    switch (g_state) {
    case ST_TITLE: update_title(); break;
    case ST_STORY: update_story(); break;
    case ST_INTRO: update_intro(); break;
    case ST_PLAY: update_play(); break;
    case ST_PAUSE: update_pause(); break;
    case ST_DIALOG: update_dialog(); break;
    case ST_CLEAR: update_clear(); break;
    case ST_OVER: update_over(); break;
    case ST_ENDING: update_ending(); break;
    default: break;
    }
}

/* ------------------------------------------------------------------ */

/* Test hook: lets the GDB test harness park the CPU at a safe call
   boundary before injecting calls to game functions. */
__attribute__((noinline, used)) void gdb_idle_hook(void)
{
    __asm volatile("" ::: "memory");
}

int main(void)
{
    REG_DISPCNT = 0x0404;   /* mode 4, page A, BG2 enabled */
    clear_page(PAGE_A, C_NAVY_D);
    clear_page(PAGE_B, C_NAVY_D);
    for (int i = 0; i < C_COUNT; i++) BG_PALETTE[i] = PAL_DATA[i];
    snd_init();
    load_save();
    to_title();
    g_boss_spawn_t = 420;

    for (;;) {
        while (REG_VCOUNT >= 160) {}
        while (REG_VCOUNT < 160) {}
        gdb_idle_hook();
        flip();
        g_keys = (int)((~REG_KEYINPUT) & 0x03FFu);
        g_pressed = g_keys & ~g_prev;
        update();
        g_prev = g_keys;
        update_sfx();
        draw();
    }
    return 0;
}
