/* Nepal Game Box - six small Nepal-themed GBA games
 * Made by Hemanta Bhattarai - github.com/HemantaBhattarai5i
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

#define W 240
#define H 160
#define PAGE_A ((u16*)0x06000000)
#define PAGE_B ((u16*)0x0600A000)
#define PAL ((vu16*)0x05000000)
#define WORLD_KEYS 0x03FFu

#define RGB15(r,g,b) ((u16)(((r)&31) | (((g)&31)<<5) | (((b)&31)<<10)))
enum {
    C_BLACK=0, C_NAVY, C_NAVY2, C_BLUE, C_SKY, C_WHITE, C_SNOW,
    C_RED, C_RED2, C_GOLD, C_GOLD2, C_GREEN, C_GREEN2, C_GRASS,
    C_BROWN, C_STONE, C_ORANGE, C_PINK, C_PURPLE, C_CYAN,
    C_YELLOW, C_DARK, C_MINT, C_GREY, C_ROAD, C_ROADLINE,
    C_TIGER, C_WOOD, C_CREAM, C_MAROON, C_COUNT
};
static const u16 colors[C_COUNT] = {
    RGB15(1,2,7), RGB15(3,8,24), RGB15(5,15,37), RGB15(7,18,31),
    RGB15(12,22,31), RGB15(31,31,31), RGB15(25,29,31),
    RGB15(28,5,7), RGB15(17,3,5), RGB15(31,22,5), RGB15(22,13,3),
    RGB15(5,20,10), RGB15(3,12,6), RGB15(13,23,10),
    RGB15(18,10,5), RGB15(14,15,18), RGB15(31,12,3), RGB15(28,13,20),
    RGB15(16,7,23), RGB15(8,24,27), RGB15(31,29,12), RGB15(3,4,10),
    RGB15(13,28,21), RGB15(15,18,22), RGB15(8,10,14), RGB15(24,22,15),
    RGB15(25,10,3), RGB15(18,9,4), RGB15(27,24,18), RGB15(13,4,6)
};

static int g_page;
static int g_state, g_mode, g_selected, g_frame;
static int g_keys, g_prev, g_pressed;
static int g_round, g_phase, g_done, g_choice, g_ai_choice;
static int g_player_score, g_ai_score, g_rng = 0x4E455041;
static int g_progress, g_stamina, g_weather, g_action;
static int g_last_result;
static int g_map_choice;
static int g_player_x, g_player_y;
static int g_car_x[5], g_car_dir[5];
static int g_banner_t;
static const char *g_banner = "";

enum { ST_TITLE, ST_MENU, ST_MAP, ST_GAME };
enum { GM_RPS, GM_QUIZ, GM_EVEREST, GM_WILDLIFE, GM_TRAFFIC, GM_MAP, GM_COUNT };
static const char *const game_names[GM_COUNT] = {
    "ROCK PAPER SCISSORS", "NEPAL QUIZ DUEL", "EVEREST TREK",
    "CHITWAN RANGER", "KATHMANDU TRAFFIC", "NEPAL MAP CHALLENGE"
};
static const char *const game_tags[GM_COUNT] = {
    "OUTPLAY THE COMPUTER", "YOU VS THE QUIZ AI", "CLIMB WITH SMART CHOICES",
    "READ THE WILDLIFE", "DODGE AI TRAFFIC", "FIND PLACES ON THE MAP"
};

static const char *const quiz_q[5] = {
    "WHAT IS NEPAL'S CAPITAL?", "WHICH IS THE HIGHEST PEAK?",
    "WHAT IS NEPAL'S NATIONAL FLOWER?", "WHAT IS NEPAL'S CURRENCY?",
    "WHERE IS CHITWAN NATIONAL PARK?"
};
static const char *const quiz_opts[5][4] = {
    {"KATHMANDU", "POKHARA", "JANAKPUR", "BUTWAL"},
    {"ANNAPURNA", "EVEREST", "KANCHENJUNGA", "DHAULAGIRI"},
    {"LOTUS", "JASMINE", "RHODODENDRON", "SUNFLOWER"},
    {"RUPEE", "DOLLAR", "TAKA", "YUAN"},
    {"FAR WEST", "SOUTH-CENTRAL NEPAL", "MUSTANG", "KATHMANDU"}
};
static const int quiz_ans[5] = {0, 1, 2, 0, 1};
static const char *const place_names[6] = {
    "KATHMANDU", "POKHARA", "CHITWAN", "LUMBINI", "EVEREST", "JANAKPUR"
};
static const int place_x[6] = {124, 77, 104, 49, 141, 160};
static const int place_y[6] = {25, 28, 36, 38, 13, 35};
static const int map_targets[5] = {4, 2, 0, 3, 1};
static const char *const weather_names[3] = {"CLEAR SKIES", "SNOW SQUALL", "HIGH WIND"};
static const char *const action_names[3] = {"CLIMB", "REST", "CHECK FORECAST"};
static const char *const wildlife_names[3] = {"ONE-HORNED RHINO", "BENGAL TIGER", "WILD ELEPHANT"};
static const char *const ranger_actions[3] = {"OBSERVE QUIETLY", "TAKE A PHOTO", "BACK AWAY"};

static u16 *back(void) { return g_page ? PAGE_A : PAGE_B; }
static inline void px(int x, int y, u8 c);
static void flip(void)
{
    g_page ^= 1;
    if (g_page) REG_DISPCNT |= 0x10u; else REG_DISPCNT &= ~0x10u;
}
static void clear_page(u16 *p, u8 c)
{
    u32 v = c | ((u32)c << 8); v |= v << 16;
    u32 *q = (u32*)p;
    for (int i = 0; i < W * H / 4; i++) q[i] = v;
}
static void rect(int x, int y, int w, int h, u8 c)
{
    if (w <= 0 || h <= 0) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > W) w = W - x;
    if (y + h > H) h = H - y;
    if (w <= 0 || h <= 0) return;
    u16 pair = c | ((u16)c << 8);
    for (int r = 0; r < h; r++) {
        int xx = x, remain = w;
        if (xx & 1) { px(xx++, y + r, c); remain--; }
        u16 *p = back() + (u32)(y + r) * 120 + (u32)(xx >> 1);
        while (remain >= 2) { *p++ = pair; xx += 2; remain -= 2; }
        if (remain) px(xx, y + r, c);
    }
}
static inline void px(int x, int y, u8 c)
{
    if ((unsigned)x >= W || (unsigned)y >= H) return;
    u16 *p = back() + (u32)y * 120 + (u32)(x >> 1);
    u16 v = *p;
    *p = (x & 1) ? (u16)((v & 255u) | ((u16)c << 8)) : (u16)((v & 0xFF00u) | c);
}
static void line(int x0, int y0, int x1, int y1, u8 c)
{
    int dx = x1 > x0 ? x1 - x0 : x0 - x1;
    int sx = x0 < x1 ? 1 : -1;
    int dy = y1 > y0 ? y0 - y1 : y1 - y0;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        px(x0, y0, c);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}
static u32 rnd(void)
{
    g_rng ^= g_rng << 13; g_rng ^= g_rng >> 17; g_rng ^= g_rng << 5;
    if (!g_rng) g_rng = 0x13579BDFu;
    return (u32)g_rng;
}
static int mod(int a, int b) { int r = a % b; return r < 0 ? r + b : r; }

/* Compact 3x5 pixel font. */
static const u16 font_num[10] = {
    0b111101101101111,0b010110010010111,0b111001111100111,0b111001111001111,
    0b101101111001001,0b111100111001111,0b111100111101111,0b111001010010010,
    0b111101111101111,0b111101111001111
};
static const u16 font_alpha[26] = {
    0b010101111101101,0b110101110101110,0b011100100100011,0b110101101101110,
    0b111100110100111,0b111100110100100,0b011100101101011,0b101101111101101,
    0b111010010010111,0b011001001101010,0b101101110101101,0b100100100100111,
    0b101111111101101,0b110101101101101,0b010101101101010,0b110101110100100,
    0b010101101010001,0b110101110110101,0b011100010001110,0b111010010010010,
    0b101101101101111,0b101101101101010,0b101101111111101,0b101101010101101,
    0b101101010010010,0b111001010100111
};
static u16 glyph(char c)
{
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c >= '0' && c <= '9') return font_num[c - '0'];
    if (c >= 'A' && c <= 'Z') return font_alpha[c - 'A'];
    switch (c) {
    case '!': return 0b010010010000010;
    case '?': return 0b110001010000010;
    case '-': return 0b000000111000000;
    case '.': return 0b000000000000010;
    case ',': return 0b000000000010100;
    case ':': return 0b000010000010000;
    case '/': return 0b001001010100100;
    case '+': return 0b000010111010000;
    case '\'': return 0b010010000000000;
    case '#': return 0b010111010111010;
    default: return 0;
    }
}
static int text_width(const char *s, int scale) { int n=0; while (s[n]) n++; return n ? (n*4-1)*scale : 0; }
static void text(int x, int y, const char *s, u8 c, int scale)
{
    while (*s) {
        u16 g = glyph(*s++);
        for (int r=0; r<5; r++) for (int k=0; k<3; k++)
            if (g & (1u << (14-(r*3+k)))) {
                if (scale == 1) px(x+k, y+r, c);
                else rect(x+k*scale, y+r*scale, scale, scale, c);
            }
        x += 4*scale;
    }
}
static void center(int y, const char *s, u8 c, int scale)
{ text((W - text_width(s, scale))/2, y, s, c, scale); }
static void number(int x, int y, int v, u8 c)
{
    char b[12]; int n=0;
    if (v < 0) { b[n++]='-'; v=-v; }
    char t[10]; int m=0;
    do { t[m++] = '0' + v%10; v/=10; } while (v && m<9);
    while (m) { b[n++]=t[--m]; }
    b[n]=0;
    text(x,y,b,c,1);
}
static void panel(int x, int y, int w, int h, u8 fill, u8 edge)
{
    rect(x,y,w,h,C_DARK); rect(x+2,y+2,w-4,h-4,fill);
    rect(x+2,y+2,w-4,2,edge); rect(x+2,y+h-4,w-4,2,edge);
    rect(x+2,y+2,2,h-4,edge); rect(x+w-4,y+2,2,h-4,edge);
}
static void header(const char *s)
{
    rect(0,0,240,18,C_NAVY); rect(0,17,240,1,C_GOLD2);
    text(6,5,s,C_WHITE,1);
    text(173,5,"NEPAL 6",C_GOLD,1);
}

/* Simplified illustrated Nepal silhouette with six landmark pins. */
static const s16 map_vx[28] = {5,15,25,38,49,61,73,86,99,112,126,139,153,167,180,193,204,214,220,214,205,192,179,164,149,134,119,104};
static const s16 map_vy[28] = {22,11,15,7,13,8,16,10,17,12,18,10,17,13,20,15,23,21,28,34,32,41,38,47,41,49,43,50};
static void draw_nepal_map(int x, int y, int w, int h, int selected, int labels)
{
    int minx=5,maxx=220,miny=7,maxy=50;
    rect(x,y,w,h,C_NAVY2);
    /* fill polygon by scanline intersections */
    for (int yy=0; yy<h; yy++) {
        int py=miny + yy*(maxy-miny)/(h?h:1);
        int ints[32], n=0;
        for (int i=0,j=27;i<28;j=i++) {
            int yi=map_vy[i], yj=map_vy[j];
            if ((yi<=py && yj>py) || (yj<=py && yi>py)) {
                int xi=map_vx[i], xj=map_vx[j];
                ints[n++]=xi+(py-yi)*(xj-xi)/(yj-yi);
            }
        }
        for (int a=0;a<n;a++) for (int b=a+1;b<n;b++) if (ints[b]<ints[a]) { int t=ints[a];ints[a]=ints[b];ints[b]=t; }
        for (int a=0;a+1<n;a+=2) {
            int lx=x+(ints[a]-minx)*w/(maxx-minx);
            int rx=x+(ints[a+1]-minx)*w/(maxx-minx);
            int sy=y+yy;
            rect(lx,sy,rx-lx+1,1,((yy/3)&1)?C_GREEN:C_MINT);
            if (yy%7==0) rect(lx,sy,rx-lx+1,1,C_GREEN);
        }
    }
    for (int i=0,j=27;i<28;j=i++) {
        int x0=x+(map_vx[j]-minx)*w/(maxx-minx), y0=y+(map_vy[j]-miny)*h/(maxy-miny);
        int x1=x+(map_vx[i]-minx)*w/(maxx-minx), y1=y+(map_vy[i]-miny)*h/(maxy-miny);
        line(x0,y0,x1,y1,C_GOLD);
    }
    for (int i=0;i<6;i++) {
        int cx=x+(place_x[i]-minx)*w/(maxx-minx);
        int cy=y+(place_y[i]-miny)*h/(maxy-miny);
        rect(cx-2,cy-2,5,5,(i==selected)?C_RED:C_GOLD);
        px(cx,cy,C_WHITE);
        if (labels && w>160) {
            int lx=cx+4, ly=cy-2;
            if (lx>208) lx=cx-text_width(place_names[i],1)-3;
            text(lx,ly,place_names[i],C_WHITE,1);
        }
    }
}

static void sound(u16 period, int frames)
{
    REG_SOUND1CNT_L=0;
    REG_SOUND1CNT_H=(u16)(0xF000u | ((frames>15?15:frames)<<8) | 0x0080u);
    REG_SOUND1CNT_X=(u16)(0x8000u | (2048u-period));
}
static void set_banner(const char *s) { g_banner=s; g_banner_t=45; }
static void begin_game(int mode)
{
    g_mode=mode; g_state=ST_GAME; g_round=0; g_phase=0; g_done=0;
    g_choice=1; g_ai_choice=0; g_player_score=0; g_ai_score=0;
    g_progress=0; g_stamina=6; g_weather=0; g_action=0;
    g_last_result=0; g_map_choice=0;
    g_player_x=4; g_player_y=6;
    for (int i=0;i<5;i++) { g_car_x[i]=mod(i*3+1,8); g_car_dir[i]=(i&1)?1:-1; }
    set_banner("GOOD LUCK!");
}
static void return_menu(void) { g_state=ST_MENU; g_done=0; g_banner_t=0; sound(1800,4); }
static int rps_result(int p,int a) { if(p==a)return 0; return ((p-a+3)%3==1)?1:-1; }
static const char *const rps_name[3] = {"ROCK","PAPER","SCISSORS"};
static void rps_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    if (!g_phase) {
        if (g_pressed & KEY_LEFT) g_choice=mod(g_choice+2,3);
        if (g_pressed & KEY_RIGHT) g_choice=mod(g_choice+1,3);
        if (g_pressed & KEY_A) {
            /* AI adapts a little to repeated choices, but remains beatable. */
            if (g_round>0 && (rnd()%100)<55) g_ai_choice=(g_choice+1)%3;
            else g_ai_choice=(int)(rnd()%3u);
            int r=rps_result(g_choice,g_ai_choice);
            if (r>0) g_player_score++; else if (r<0) g_ai_score++;
            g_last_result=r; g_phase=1; sound(r>0?1100:r<0?450:800,5);
        }
    } else if (g_pressed & KEY_A) {
        g_round++; g_phase=0;
        if (g_round>=5) g_done=1;
    }
}
static void quiz_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    if (!g_phase) {
        if (g_pressed & KEY_UP) g_choice=mod(g_choice+3,4);
        if (g_pressed & KEY_DOWN) g_choice=mod(g_choice+1,4);
        if (g_pressed & KEY_A) {
            int answer=quiz_ans[g_round];
            if (g_choice==answer) g_player_score++;
            /* AI knows most basic facts; occasional mistake keeps it fair. */
            g_ai_choice=((rnd()%100u)<78u)?answer:(int)(rnd()%4u);
            if (g_ai_choice==answer) g_ai_score++;
            g_phase=1; sound(g_choice==answer?1050:420,5);
        }
    } else if (g_pressed & KEY_A) {
        g_round++; g_phase=0; g_choice=(int)(rnd()%4u);
        if (g_round>=5) g_done=1;
    }
}
static void everest_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    if (g_pressed & KEY_LEFT) g_action=mod(g_action+2,3);
    if (g_pressed & KEY_RIGHT) g_action=mod(g_action+1,3);
    if ((g_pressed & KEY_A) && g_action==2) {
        g_weather=(int)(rnd()%3u); set_banner(weather_names[g_weather]); sound(1300,3);
    } else if (g_pressed & KEY_A) {
        g_weather=(int)(rnd()%3u);
        if (g_action==0) {
            if (g_weather==0) { g_progress+=2; g_stamina--; set_banner("CLEAR! STRONG CLIMB +2"); }
            else if (g_weather==1) { g_progress++; g_stamina-=2; set_banner("SNOW! SLOW CLIMB"); }
            else { g_stamina-=2; set_banner("WIND PUSHES YOU BACK"); }
        } else {
            g_stamina+=2; if(g_stamina>6)g_stamina=6;
            if(g_weather==2)g_stamina++;
            set_banner(g_weather==1?"REST IN THE SHELTER":"REST AND RECOVER");
        }
        g_round++; g_action=0;
        if (g_progress>=6) { g_done=1; g_player_score=1; set_banner("EVEREST SUMMIT REACHED!"); sound(1500,8); }
        else if (g_stamina<=0 || g_round>=8) { g_done=1; set_banner("TREK OVER - TRY A NEW ROUTE"); }
    }
}
static void wildlife_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    if (g_pressed & KEY_LEFT) g_action=mod(g_action+2,3);
    if (g_pressed & KEY_RIGHT) g_action=mod(g_action+1,3);
    if (g_pressed & KEY_A) {
        int mood=(int)(rnd()%3u); /* calm, curious, or a warning display */
        int points=0;
        if (mood==0) points=(g_action==0)?2:(g_action==1)?1:0;
        else if (mood==1) points=(g_action==1)?2:(g_action==0)?1:1;
        else points=(g_action==2)?3:(g_action==0)?0:-1;
        if(points<0)points=0;
        g_player_score+=points;
        g_ai_score+=(int)(rnd()%3u==0?2u:1u); /* AI ranger score */
        g_last_result=mood;
        g_round++; g_action=0;
        if (g_round>=5) { g_done=1; set_banner("RANGER FIELD REPORT COMPLETE"); }
        else set_banner(mood==2?"WARNING DISPLAY - GIVE SPACE":"WILDLIFE OBSERVED SAFELY");
        sound(mood==2?500:1000,4);
    }
}
static void traffic_move(void)
{
    for (int i=0;i<5;i++) g_car_x[i]=mod(g_car_x[i]+g_car_dir[i],8);
    for (int i=0;i<5;i++) if (g_player_y==i+1 && g_player_x==g_car_x[i]) {
        g_done=1; g_player_score=0; set_banner("TRAFFIC! TRY AGAIN"); sound(380,8); return;
    }
}
static void traffic_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    int moved=0;
    if (g_pressed & KEY_LEFT) { if(g_player_x>0)g_player_x--; moved=1; }
    if (g_pressed & KEY_RIGHT) { if(g_player_x<7)g_player_x++; moved=1; }
    if (g_pressed & KEY_UP) { if(g_player_y>0)g_player_y--; moved=1; }
    if (g_pressed & KEY_DOWN) { if(g_player_y<6)g_player_y++; moved=1; }
    if (moved) {
        if (g_player_y==0) { g_done=1; g_player_score=1; set_banner("DURBAR SQUARE REACHED!"); sound(1500,8); return; }
        traffic_move();
    } else if ((g_frame%18)==0) traffic_move();
}
static void map_play(void)
{
    if (g_done) {
        if (g_pressed & KEY_B) return_menu();
        else if (g_pressed & KEY_A) begin_game(g_mode);
        return;
    }
    if (g_pressed & KEY_LEFT) g_map_choice=mod(g_map_choice+5,6);
    if (g_pressed & KEY_RIGHT) g_map_choice=mod(g_map_choice+1,6);
    if (g_pressed & KEY_A) {
        int target=map_targets[g_round];
        if(g_map_choice==target)g_player_score++;
        if((rnd()%100u)<75u)g_ai_score++;
        g_phase=1;
        if(g_round>=4)g_done=1;
        else g_round++;
        sound(g_map_choice==target?1100:420,5);
    }
    if (g_phase && (g_pressed & KEY_B)) g_phase=0;
}
static void update_game(void)
{
    if (g_pressed & KEY_START) { return_menu(); return; }
    if (g_pressed & KEY_B && !g_done && g_mode!=GM_TRAFFIC) { return_menu(); return; }
    switch(g_mode) {
    case GM_RPS:rps_play();break;
    case GM_QUIZ:quiz_play();break;
    case GM_EVEREST:everest_play();break;
    case GM_WILDLIFE:wildlife_play();break;
    case GM_TRAFFIC:traffic_play();break;
    case GM_MAP:map_play();break;
    }
}

static void update_logic(void)
{
    if(g_banner_t>0)g_banner_t--;
    switch(g_state) {
    case ST_TITLE:
        if(g_pressed&(KEY_A|KEY_START)){g_state=ST_MENU;sound(1200,5);}
        break;
    case ST_MENU:
        if(g_pressed&KEY_UP)g_selected=mod(g_selected+GM_COUNT-1,GM_COUNT);
        if(g_pressed&KEY_DOWN)g_selected=mod(g_selected+1,GM_COUNT);
        if(g_pressed&KEY_SELECT){g_state=ST_MAP;g_map_choice=0;}
        else if(g_pressed&KEY_A)begin_game(g_selected);
        else if(g_pressed&KEY_B)g_state=ST_TITLE;
        break;
    case ST_MAP:
        if(g_pressed&KEY_B)g_state=ST_MENU;
        else if(g_pressed&KEY_A)begin_game(GM_MAP);
        break;
    case ST_GAME:update_game();break;
    }
}
static void update(void)
{
    g_frame++;
    g_keys=(int)((~REG_KEYINPUT)&WORLD_KEYS);
    g_pressed=g_keys&~g_prev;
    g_prev=g_keys;
    update_logic();
}

static void draw_sky(void)
{
    rect(0,0,240,160,C_NAVY);
    for(int i=0;i<35;i++) {
        int x=mod(i*59+g_frame/11,240), y=mod(i*31+4,73);
        px(x,y,(i%4)?C_CYAN:C_WHITE);
    }
}
static void draw_mountain(int x,int y,int w,int h)
{
    for(int k=0;k<w;k++) {
        int peak=w/2;
        int hh=(k<=peak)?(h*k/(peak?peak:1)):(h*(w-k)/(w-peak));
        rect(x+k,y+h-hh,1,hh,C_BLUE);
        if(k>peak-6&&k<peak+7&&hh>h-9)px(x+k,y+h-hh,C_SNOW);
    }
}
static void draw_nepal_map(int x, int y, int w, int h, int selected, int labels);
static void draw_footer(void)
{
    rect(0,151,240,9,C_NAVY); text(4,153,"HEMANTA BHATTARAI  -  GITHUB.COM/HEMANTABHATTARAI5I",C_GOLD,1);
}
static void draw_title(void)
{
    draw_sky();
    draw_mountain(0,72,80,54); draw_mountain(55,58,100,70); draw_mountain(150,75,90,52);
    rect(0,125,240,26,C_GREEN); rect(0,124,240,2,C_MINT);
    draw_nepal_map(73,36,94,23,-1,0);
    center(8,"NEPAL GAME BOX",C_GOLD,3);
    center(64,"SIX MINI GAMES  -  ONE ADVENTURE",C_WHITE,1);
    center(86,"PRESS A OR START",C_GOLD,2);
    center(112,"ROCK PAPER SCISSORS  -  NEPAL QUIZ",C_CYAN,1);
    center(121,"EVEREST  -  CHITWAN  -  KATHMANDU  -  MAP",C_CYAN,1);
    draw_footer();
}
static void draw_menu(void)
{
    draw_sky(); header("CHOOSE A GAME");
    panel(5,23,230,124,C_NAVY2,C_GOLD2);
    for(int i=0;i<GM_COUNT;i++) {
        int y=31+i*18;
        if(i==g_selected) { rect(10,y-2,119,15,C_BLUE); rect(10,y-2,2,15,C_GOLD); }
        number(16,y,i+1,i==g_selected?C_GOLD:C_GREY);
        text(29,y,game_names[i],i==g_selected?C_WHITE:C_GREY,1);
    }
    draw_nepal_map(137,43,88,23,-1,0);
    center(74,"NEPAL",C_GOLD,2);
    text(140,90,"D-PAD SELECT",C_WHITE,1);
    text(140,100,"A  PLAY",C_MINT,1);
    text(140,110,"SELECT  MAP",C_CYAN,1);
    text(140,120,"B  TITLE",C_GREY,1);
    text(12,137,game_tags[g_selected],C_GOLD,1);
    draw_footer();
}
static void draw_map_screen(void)
{
    draw_sky(); header("NEPAL MAP EXPLORER");
    panel(7,23,226,124,C_NAVY2,C_GOLD2);
    draw_nepal_map(17,35,206,62,-1,0);
    text(18,102,"WEST",C_CYAN,1); text(196,102,"EAST",C_CYAN,1);
    text(18,113,"KATHMANDU  POKHARA  CHITWAN",C_WHITE,1);
    text(18,123,"LUMBINI  EVEREST  JANAKPUR",C_WHITE,1);
    center(136,"A: MAP CHALLENGE    B: BACK",C_GOLD,1);
    draw_footer();
}
static void game_frame(const char *title,const char *sub)
{
    draw_sky(); header(title);
    panel(8,22,224,124,C_NAVY2,C_GOLD2);
    if(sub&&*sub)center(29,sub,C_CYAN,1);
}
static void draw_score(void)
{
    text(16,141,"YOU",C_MINT,1); number(38,141,g_player_score,C_WHITE);
    text(72,141,"AI",C_RED,1); number(84,141,g_ai_score,C_WHITE);
}
static void draw_done(const char *message)
{
    panel(20,54,200,50,C_NAVY,C_GOLD);
    center(61,message,C_GOLD,1);
    center(76,"A PLAY AGAIN",C_WHITE,1);
    center(87,"B GAME MENU",C_CYAN,1);
}
static void draw_rps(void)
{
    game_frame("ROCK PAPER SCISSORS","BEST OF FIVE  -  COMPUTER AI");
    text(18,42,"CHOOSE YOUR HAND",C_WHITE,1);
    for(int i=0;i<3;i++) {
        int x=24+i*66;
        if(i==g_choice&&!g_phase)panel(x,59,58,35,C_BLUE,C_GOLD);
        else panel(x,59,58,35,C_NAVY,C_GREY);
        center(68,rps_name[i],i==g_choice?C_GOLD:C_WHITE,1);
        if(i==0){ rect(x+23,78,13,10,C_BROWN);rect(x+26,74,7,5,C_CREAM); }
        if(i==1){ rect(x+23,77,13,12,C_CYAN); for(int k=0;k<4;k++)line(x+24+k*3,77,x+24+k*3,89,C_WHITE); }
        if(i==2){ line(x+24,78,x+37,87,C_RED);line(x+37,78,x+24,87,C_RED);rect(x+20,75,5,5,C_CREAM);rect(x+36,75,5,5,C_CREAM); }
    }
    text(18,103,"LEFT/RIGHT CHOOSE  -  A THROW",C_WHITE,1);
    if(g_phase) {
        text(21,112,"YOU",C_MINT,1); text(42,112,rps_name[g_choice],C_WHITE,1);
        text(126,112,"AI",C_RED,1); text(145,112,rps_name[g_ai_choice],C_GOLD,1);
        if(g_last_result>0)center(122,"YOU WIN ROUND!",C_GOLD,1);
        else if(g_last_result<0)center(122,"AI WINS ROUND",C_RED,1);
        else center(122,"DRAW ROUND",C_CYAN,1);
        center(130,"A NEXT ROUND",C_WHITE,1);
    } else center(120,"AI PICKS A COUNTER OR RANDOM MOVE",C_GREY,1);
    draw_score();
    if(g_done) draw_done(g_player_score>g_ai_score?"YOU BEAT THE AI!":g_player_score<g_ai_score?"AI WINS THIS MATCH":"MATCH DRAWN");
    draw_footer();
}
static void draw_quiz(void)
{
    game_frame("NEPAL QUIZ DUEL","FIVE QUESTIONS - CHALLENGE THE QUIZ AI");
    text(17,43,quiz_q[g_round],C_GOLD,1);
    for(int i=0;i<4;i++) {
        int y=60+i*15;
        if(i==g_choice&&!g_phase)rect(17,y-2,205,13,C_BLUE);
        text(23,y,i==0?"A":i==1?"B":i==2?"C":"D",i==g_choice?C_GOLD:C_GREY,1);
        text(37,y,quiz_opts[g_round][i],i==g_choice?C_WHITE:C_GREY,1);
        if(g_phase&&i==quiz_ans[g_round])text(200,y,"OK",C_MINT,1);
    }
    if(g_phase) {
        text(20,124,g_choice==quiz_ans[g_round]?"CORRECT!":"NOT QUITE - LEARN A FACT",g_choice==quiz_ans[g_round]?C_MINT:C_RED,1);
        text(20,135,"A NEXT QUESTION",C_GOLD,1);
    } else text(20,124,"UP/DOWN PICK  -  A ANSWER",C_WHITE,1);
    draw_score();
    if(g_done)draw_done(g_player_score>g_ai_score?"NEPAL KNOWLEDGE CHAMPION!":g_player_score<g_ai_score?"QUIZ AI WINS":"QUIZ DRAW");
    draw_footer();
}
static void draw_everest(void)
{
    game_frame("EVEREST TREK","WEATHER IS THE COMPUTER OPPONENT");
    draw_mountain(54,48,132,52);
    rect(96,66,48,7,C_SNOW); rect(104,73,32,8,C_SNOW);
    text(24,104,"SUMMIT",C_GOLD,1); number(66,104,g_progress,C_WHITE); text(78,104,"/ 6",C_GREY,1);
    text(135,104,"STAMINA",C_CYAN,1); number(189,104,g_stamina,C_WHITE);
    for(int i=0;i<6;i++) { rect(24+i*28,117,22,5,i<g_stamina?C_MINT:C_DARK); }
    text(20,132,"LEFT/RIGHT ACTION  -  A GO",C_WHITE,1);
    text(30,77,weather_names[g_weather],C_GOLD,1);
    for(int i=0;i<3;i++) panel(16+i*70,88,68,19,g_action==i?C_BLUE:C_NAVY,g_action==i?C_GOLD:C_GREY);
    text(34,95,action_names[0],C_WHITE,1);
    text(102,95,action_names[1],C_WHITE,1);
    text(154,95,action_names[2],C_WHITE,1);
    if(g_done)draw_done(g_player_score?"YOU REACHED THE SUMMIT!":"THE MOUNTAIN WINS TODAY");
    draw_footer();
}
static void draw_wildlife(void)
{
    game_frame("CHITWAN RANGER","SAFE WILDLIFE PHOTO CHALLENGE VS AI");
    rect(32,59,176,44,C_GREEN); rect(40,66,160,29,C_GRASS);
    /* stylized rhino/tiger/elephant */
    rect(93,68,53,24,C_BROWN); rect(102,61,27,17,C_BROWN);
    rect(123,63,20,7,C_CREAM); rect(100,67,6,5,C_BLACK);
    rect(84,86,10,10,C_BROWN); rect(145,86,10,10,C_BROWN);
    rect(132,75,3,3,C_BLACK);
    for(int i=0;i<6;i++)line(98+i*8,72,94+i*8,88,C_TIGER);
    text(28,48,wildlife_names[g_round%3],C_GOLD,1);
    text(24,107,"WILDLIFE MOOD:",C_WHITE,1);
    text(118,107,g_last_result==2?"WARNING DISPLAY":"CALM / CURIOUS",g_last_result==2?C_RED:C_MINT,1);
    text(24,108,"D-PAD CHOOSE  -  A ACT",C_CYAN,1);
    for(int i=0;i<3;i++) {
        int y=116+i*8;
        if(i==g_action)rect(22,y-1,196,8,C_BLUE);
        text(30,y,ranger_actions[i],i==g_action?C_GOLD:C_WHITE,1);
    }
    text(24,133,"KEEP DISTANCE. NEVER FEED OR APPROACH.",C_GREY,1);
    draw_score();
    if(g_done)draw_done(g_player_score>=g_ai_score?"RANGER REPORT: GREAT WORK":"AI RANGER SCORED HIGHER");
    draw_footer();
}
static void draw_traffic(void)
{
    game_frame("KATHMANDU TRAFFIC DASH","AI TRAFFIC MOVES - REACH THE TEMPLE");
    for(int row=0;row<7;row++) {
        int y=40+row*12;
        rect(23,y,194,11,(row==0)?C_GREEN:(row==6)?C_GREEN:C_ROAD);
        if(row>0&&row<6) for(int x=27;x<214;x+=20)rect(x,y+5,10,1,C_ROADLINE);
    }
    for(int i=0;i<5;i++) {
        int row=i+1,x=27+g_car_x[i]*23,y=41+row*12;
        rect(x,y,15,8,(i&1)?C_RED:C_GOLD);
        rect(x+3,y-1,8,3,C_CYAN); rect(x+2,y+7,3,2,C_BLACK); rect(x+11,y+7,3,2,C_BLACK);
    }
    int px0=28+g_player_x*23,py0=42+g_player_y*12;
    rect(px0,py0,11,8,C_MINT); rect(px0+3,py0-2,5,3,C_WHITE);
    center(133,"D-PAD MOVE - WATCH THE TRAFFIC",C_WHITE,1);
    center(142,"A RETRY AFTER A CRASH",C_GOLD,1);
    if(g_done)draw_done(g_player_score?"SAFE ARRIVAL AT DURBAR SQUARE":"OOPS! TRY A DIFFERENT LANE");
    draw_footer();
}
static void draw_map_game(void)
{
    game_frame("NEPAL MAP CHALLENGE","FIND THE PLACE BEFORE THE AI");
    draw_nepal_map(17,39,206,58,g_map_choice,0);
    if(!g_done) {
        text(24,105,"FIND:",C_WHITE,1); text(52,105,place_names[map_targets[g_round]],C_GOLD,1);
        text(24,116,"YOUR PIN:",C_WHITE,1); text(77,116,place_names[g_map_choice],C_MINT,1);
        text(24,128,"LEFT/RIGHT MOVE PIN  -  A LOCK IT",C_CYAN,1);
    }
    draw_score();
    if(g_done)draw_done(g_player_score>g_ai_score?"MAP CHAMPION!":g_player_score<g_ai_score?"AI KNOWS THE MAP BETTER":"MAP CHALLENGE DRAW");
    draw_footer();
}
static void draw_game(void)
{
    switch(g_mode) {
    case GM_RPS:draw_rps();break;
    case GM_QUIZ:draw_quiz();break;
    case GM_EVEREST:draw_everest();break;
    case GM_WILDLIFE:draw_wildlife();break;
    case GM_TRAFFIC:draw_traffic();break;
    case GM_MAP:draw_map_game();break;
    }
    if(g_banner_t>0 && g_banner && *g_banner && g_mode!=GM_EVEREST) {
        panel(24,26,192,15,C_NAVY,C_GOLD2); center(31,g_banner,C_GOLD,1);
    }
}
static void draw(void)
{
    switch(g_state) {
    case ST_TITLE:draw_title();break;
    case ST_MENU:draw_menu();break;
    case ST_MAP:draw_map_screen();break;
    case ST_GAME:draw_game();break;
    default:rect(0,0,240,160,C_BLACK);break;
    }
}

/* GDB-friendly hooks for automated emulator smoke tests. */
__attribute__((noinline, used)) void test_idle_hook(void) { __asm volatile("" ::: "memory"); }
__attribute__((noinline, used)) void test_step(int pressed) { g_frame++; g_pressed=pressed; update_logic(); }
__attribute__((noinline, used)) void test_begin(int mode) { begin_game(mode); }
__attribute__((noinline, used)) void test_render(void) { draw(); }

int main(void)
{
    REG_DISPCNT=0x0404;
    clear_page(PAGE_A,C_NAVY); clear_page(PAGE_B,C_NAVY);
    for(int i=0;i<C_COUNT;i++)PAL[i]=colors[i];
    REG_SOUNDCNT_X=0x0080; REG_SOUNDCNT_L=0x1177; REG_SOUNDCNT_H=0x0002;
    g_state=ST_TITLE; g_selected=0; g_rng=0x4E455041u;
    for(;;) {
        while(REG_VCOUNT>=160){}
        while(REG_VCOUNT<160){}
        test_idle_hook();
        flip(); update(); draw();
    }
    return 0;
}
