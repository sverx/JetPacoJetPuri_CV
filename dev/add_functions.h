// additional functions for metasprites
extern unsigned char SpriteTable[MAXSPRITES*4];
extern unsigned char SpriteNextFree;

void SG_addMetaSprite1x1 (unsigned char x, unsigned char y, const unsigned char *mt);
void SG_addMetaSprite (unsigned char x, unsigned char y, const unsigned char *mt);
unsigned char *SG_getStp (void);
void SG_setStp (unsigned char *s);

void SG_fillTile (unsigned char tile, unsigned int count);
void SG_setUpdateList (unsigned char *ul);
void SG_doUpdateList (void);

// other common defines
#define SGT_BASE   SGTADDRESS
#define PGT_BASE   PGTADDRESS
#define CGT_BASE   CGTADDRESS

#define PATTERN_DATA_BANK_A  0
#define PATTERN_DATA_BANK_B  (256*8)
#define PATTERN_DATA_BANK_C  (256*8*2)

#define HI(x)       ((x)>>8)
#define LO(x)       ((x)&0xFF)

/* define VDPControlPort (SDCC z80 syntax) */
__sfr __at 0xBF VDPControlPort;
/* define VDPDataPort */
__sfr __at 0xBE VDPDataPort;
