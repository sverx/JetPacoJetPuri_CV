// additional functions for metasprites
#include "../../SGlib/SGlib.h"
#include "add_functions.h"

void SG_addMetaSprite1x1 (unsigned char x, unsigned char y, const unsigned char *mt) {
  unsigned char *stp = &SpriteTable[SpriteNextFree*4];
  mt += 2;
  *stp ++ = y;
  *stp ++ = x;
  *stp ++ = *mt ++;
  *stp ++ = *mt ++;

  if (*mt == 0x80) {
    SpriteNextFree++;
    return;
  }

  mt += 2;
  *stp ++ = y;
  *stp ++ = x;
  *stp ++ = *mt ++;
  *stp ++ = *mt ++;
  SpriteNextFree+=2;
}

void SG_addMetaSprite (unsigned char x, unsigned char y, const unsigned char *mt) {
  unsigned char *stp = &SpriteTable[SpriteNextFree*4];
  while (0x80 != *mt) {
    *stp ++ = y + *mt++;
    *stp ++ = x + *mt++;
    *stp ++ = *mt ++;
    *stp ++ = *mt ++;
    SpriteNextFree++;
  }
}

unsigned char *SG_getStp (void) {
  return &(SpriteTable[SpriteNextFree*4]);
}

void SG_setStp (unsigned char *s) {
  SpriteNextFree = (s-SpriteTable)/4;
}


void SG_fillTile (unsigned char tile, unsigned int count) {
	while (count --) {
    VDPDataPort=tile;
  }
}

// Update list support: blast bg updates in VBLANK
// (simple, preliminary version, mimicks old neslib's)
unsigned char   *updateList;
unsigned char   *ulp;
unsigned char   ulpMsb;

// Update list functions:
// Nametable updates during frame time are slow.
// So we buffer them and send them to VRAM during VBlank
void SG_setUpdateList (unsigned char *ul) {
	updateList = ul;
}

void SG_doUpdateList (void) {
	ulp = updateList;
	while (1) {
		ulpMsb = *ulp; ++ ulp;
		if (ulpMsb == 0xff) break;
		VDPControlPort = *ulp ++;
		VDPControlPort = ulpMsb | 0x40;
		VDPDataPort = *ulp ++;
	}
}
