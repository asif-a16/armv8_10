#include "graphics.h"

#include <stdint.h>

#include "display.h"
#include "uart.h"

uint8_t BUFFER[3 * WIDTH * HEIGHT];

#define PITCH (WIDTH * 3)

void rect(int x, int y, int w, int h, int color) {
  uint8_t r = RED(color);
  uint8_t g = GREEN(color);
  uint8_t b = BLUE(color);

  for (int sy = 0; sy < h; sy++) {
    for (int sx = 0; sx < w; sx++) {
      int px = x + sx;
      int py = y + sy;
      int pixel_index = (py * WIDTH + px) * 3;

      // set color for RGB channels
      BUFFER[pixel_index] = r;      // Red
      BUFFER[pixel_index + 1] = g;  // Green
      BUFFER[pixel_index + 2] = b;  // Blue
    }
  }
}

void draw_chess_board() {
  int board_size = (WIDTH < HEIGHT) ? WIDTH : HEIGHT;  // choose the smaller dimension
  int square_size = board_size / 8;                    // each square size
  int board_pixel_size = square_size * 8;              // total size of the chess board in pixels

  // calculate the starting position to center the board
  int start_x = 0;
  int start_y = (HEIGHT - board_pixel_size) / 2;

  // draw the chess board
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      // determine color of the square (black or white)
      int color = ((x + y) % 2 == 0) ? CHESS_BOARD_WHITE : CHESS_BOARD_BLACK;

      // blit each square
      rect(start_x + x * square_size, start_y + y * square_size, square_size, square_size, color);
    }
  }
}

typedef struct {
  unsigned char magic[4];
  unsigned int size;
  unsigned char type;
  unsigned char features;
  unsigned char width;
  unsigned char height;
  unsigned char baseline;
  unsigned char underline;
  unsigned short fragments_offs;
  unsigned int characters_offs;
  unsigned int ligature_offs;
  unsigned int kerning_offs;
  unsigned int cmap_offs;
} __attribute__((packed)) sfn_t;

void lfb_proprint(int x, int y, char *s, int color) {
  sfn_t *font = (sfn_t *)&_binary_src_font_sfn_start;
  unsigned char *ptr, *chr, *frg;
  unsigned int c;
  unsigned long o, p;
  int i, j, k, l, m, n;

  while (*s) {
    // UTF-8 to UNICODE code point
    if ((*s & 128) != 0) {
      if (!(*s & 32)) {
        c = ((*s & 0x1F) << 6) | (*(s + 1) & 0x3F);
        s += 1;
      } else if (!(*s & 16)) {
        c = ((*s & 0xF) << 12) | ((*(s + 1) & 0x3F) << 6) | (*(s + 2) & 0x3F);
        s += 2;
      } else if (!(*s & 8)) {
        c = ((*s & 0x7) << 18) | ((*(s + 1) & 0x3F) << 12) | ((*(s + 2) & 0x3F) << 6) | (*(s + 3) & 0x3F);
        s += 3;
      } else
        c = 0;
    } else
      c = *s;
    s++;
    // handle carrige return
    if (c == '\r') {
      x = 0;
      continue;
    } else
      // new line
      if (c == '\n') {
        x = 0;
        y += font->height;
        continue;
      }
    // find glyph, look up "c" in Character Table
    for (ptr = (unsigned char *)font + font->characters_offs, chr = 0, i = 0; i < 0x110000; i++) {
      if (ptr[0] == 0xFF) {
        i += 65535;
        ptr++;
      } else if ((ptr[0] & 0xC0) == 0xC0) {
        j = (((ptr[0] & 0x3F) << 8) | ptr[1]);
        i += j;
        ptr += 2;
      } else if ((ptr[0] & 0xC0) == 0x80) {
        j = (ptr[0] & 0x3F);
        i += j;
        ptr++;
      } else {
        if ((unsigned int)i == c) {
          chr = ptr;
          break;
        }
        ptr += 6 + ptr[1] * (ptr[0] & 0x40 ? 6 : 5);
      }
    }
    if (!chr) continue;
    // uncompress and display fragments
    ptr = chr + 6;
    o = (unsigned long)BUFFER + y * PITCH + x * 3;  // Note the change to x * 3
    for (i = n = 0; i < chr[1]; i++, ptr += chr[0] & 0x40 ? 6 : 5) {
      if (ptr[0] == 255 && ptr[1] == 255) continue;
      frg = (unsigned char *)font + (chr[0] & 0x40 ? ((ptr[5] << 24) | (ptr[4] << 16) | (ptr[3] << 8) | ptr[2]) : ((ptr[4] << 16) | (ptr[3] << 8) | ptr[2]));
      if ((frg[0] & 0xE0) != 0x80) continue;
      o += (int)(ptr[1] - n) * PITCH;
      n = ptr[1];
      k = ((frg[0] & 0x1F) + 1) << 3;
      j = frg[1] + 1;
      frg += 2;
      for (m = 1; j; j--, n++, o += PITCH) {
        for (p = o, l = 0; l < k; l++, p += 3, m <<= 1) {  // Note the change to p += 3
          if (m > 0x80) {
            frg++;
            m = 1;
          }
          if (*frg & m) {
            ((unsigned char *)p)[0] = (color >> 16) & 0xFF;  // Red
            ((unsigned char *)p)[1] = (color >> 8) & 0xFF;   // Green
            ((unsigned char *)p)[2] = color & 0xFF;          // Blue
          }
        }
      }
    }
    // add advances
    x += chr[4] + 1;
    y += chr[5];
  }
}

void draw_terminal() {
  int board_size = (WIDTH < HEIGHT) ? WIDTH : HEIGHT; 
  rect(board_size, 0, WIDTH - board_size, HEIGHT, BLACK);
  
  lfb_proprint(board_size + 10, 10, "Current chess game", WHITE);
}

void graphics_init() {
  disp_init();

  rect(0, 0, WIDTH, HEIGHT, BACKGROUND);
  draw_chess_board();
  draw_terminal();
  update(BUFFER, 0, 0, WIDTH, HEIGHT);
}