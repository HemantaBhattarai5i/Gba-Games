/* Minimal GBA hardware register definitions (no libgba needed) */
#ifndef GBA_H
#define GBA_H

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

#endif
