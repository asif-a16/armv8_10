#include "lfb.h"

#include "mbox.h"
#include "uart.h"

#define FBW 1024
#define FBH 768

lfb_t lfb_init() {

  lfb_t out = {0};

  volatile unsigned int mbox[36];
  mbox[0] = 35 * 4;
  mbox[1] = MBOX_REQUEST;

  mbox[2] = 0x48003;
  mbox[3] = 8;
  mbox[4] = 8;
  mbox[5] = FBW;
  mbox[6] = FBH;

  mbox[7] = 0x48004; 
  mbox[8] = 8;
  mbox[9] = 8;
  mbox[10] = FBW;
  mbox[11] = FBH;

  mbox[12] = 0x48009;
  mbox[13] = 8;
  mbox[14] = 8;
  mbox[15] = 0;
  mbox[16] = 0;

  mbox[17] = 0x48005;
  mbox[18] = 4;
  mbox[19] = 4;
  mbox[20] = 32;

  mbox[21] = 0x48006;
  mbox[22] = 4;
  mbox[23] = 4;
  mbox[24] = 1;

  mbox[25] = 0x40001;
  mbox[26] = 8;
  mbox[27] = 8;
  mbox[28] = 4096;
  mbox[29] = 0; 

  mbox[30] = 0x40008; 
  mbox[31] = 4;
  mbox[32] = 4;
  mbox[33] = 0; 

  mbox[34] = MBOX_TAG_LAST;

  if (mbox_call(MBOX_CH_PROP, mbox) && mbox[20] == 32 && mbox[28] != 0) {
    mbox[28] &= 0x3FFFFFFF;
    out.width = mbox[5];
    out.height = mbox[6];
    out.pitch = mbox[33];
    out.rgb = mbox[24];
    out.lfb = (void *)((unsigned long)mbox[28]);
  } else {
    uart_puts("Unable to set screen resolution\n");
  }
  return out;
}

void lfb_showpicture(lfb_t *lfb, int col) {
  unsigned char *ptr = lfb->lfb;
  for (int y = 0; y < lfb->height; y++) {
    for (int x = 0; x < lfb->width; x++) {
      *((unsigned int *)ptr) = col;
      ptr += 4;
    }
  }
}