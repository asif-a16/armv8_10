#include "graphics.h"

#include <stdint.h>
#include <string.h>

#include "bitmap.h"
#include "chess_library/chess_lib.h"
#include "chess_library/utils/arrays.h"
#include "delays.h"
#include "display.h"
#include "spi.h"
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

void draw_chess_board(FixedArray *validmoves) {
  int board_pixel_size = SQUARE_SIZE * 8;

  // calculate the starting position to center the board
  int start_x = 0;
  int start_y = (HEIGHT - board_pixel_size) / 2;

  // draw the chess board
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      int pos = (7 - y) * 8 + x;
      int color = !((x + y) % 2);
      int final_color;
      if (validmoves != 0 && isInArray(validmoves, pos)) {
        final_color = CHESS_BOARD_VALID;
      } else {
        final_color = color ? CHESS_BOARD_WHITE : CHESS_BOARD_BLACK;
      }

      // blit each square
      rect(start_x + x * SQUARE_SIZE, start_y + y * SQUARE_SIZE, SQUARE_SIZE, SQUARE_SIZE, final_color);
    }
  }
}

typedef struct {
  uint8_t magic[4];         /* SSFN magic bytes */
  uint32_t size;            /* total size in bytes */
  uint8_t type;             /* font family and style */
  uint8_t features;         /* format features and revision */
  uint8_t width;            /* overall width of the font */
  uint8_t height;           /* overall height of the font */
  uint8_t baseline;         /* horizontal baseline in grid pixels */
  uint8_t underline;        /* position of under line in grid pixels */
  uint16_t fragments_offs;  /* offset of fragments table */
  uint32_t characters_offs; /* characters table offset */
  uint32_t ligature_offs;   /* ligatures table offset */
  uint32_t kerning_offs;    /* kerning table offset */
  uint32_t cmap_offs;       /* color map offset */
} __attribute__((packed)) sfn_t;

unsigned int utf8_to_unicode(char *s) {
  int c = 0;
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
  return c;
}

unsigned char *find_glyph(sfn_t *font, unsigned int c) {
  int i, j;
  unsigned char *ptr;
  for (ptr = (unsigned char *)font + font->characters_offs, i = 0; i < 0x110000; i++) {
    if (ptr[0] == 0xFF) {
      i += 65535;
      (ptr)++;
    } else if ((ptr[0] & 0xC0) == 0xC0) {
      j = (((ptr[0] & 0x3F) << 8) | ptr[1]);
      i += j;
      ptr += 2;
    } else if ((ptr[0] & 0xC0) == 0x80) {
      j = (ptr[0] & 0x3F);
      i += j;
      (ptr)++;
    } else {
      if ((unsigned int)i == c) {
        return ptr;
      }
      ptr += 6 + ptr[1] * (ptr[0] & 0x40 ? 6 : 5);
    }
  }
  return 0;
}

void print_string(string_builder_t *sb) {
  char *s = sb->buffer;
  int x = sb->x;
  int y = sb->y;

  sfn_t *font = (sfn_t *)&_binary_src_font_sfn_start;

  unsigned char *ptr, *chr, *frg;
  unsigned int c;
  unsigned long o, p;
  int i, j, k, l, m, n;

  while (sb->length-- > 0) {
    c = utf8_to_unicode(s);
    s++;
    // handle carrige return
    if (c == '\r') {
      x = sb->x;
      continue;
    } else if (c == '\n' || x >= WIDTH - font->width) {
      x = sb->x;
      y += font->height;
      continue;
    }
    // find glyph, look up "c" in Character Table
    chr = find_glyph(font, c);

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
            ((unsigned char *)p)[0] = (sb->color >> 16) & 0b11111100;  // Red
            ((unsigned char *)p)[1] = (sb->color >> 8) & 0b11111100;   // Green
            ((unsigned char *)p)[2] = sb->color & 0b11111100;          // Blue
          }
        }
      }
    }
    // add advances
    x += chr[4] + 1;
    y += chr[5];
  }
}

coord_t string_size(char *s) {
  int length = strlen(s);

  sfn_t *font = (sfn_t *)&_binary_src_font_sfn_start;

  unsigned char *chr;
  unsigned int c;

  coord_t size = {0, 0};

  int x = 0;
  int y = 0;

  while (length-- > 0) {
    c = utf8_to_unicode(s);
    s++;
    if (c == '\r') {
      x = 0;
      continue;
    } else if (c == '\n' || x >= WIDTH - font->width) {
      x = 0;
      y += font->height;
      continue;
    }
    chr = find_glyph(font, c);
    if (!chr) continue;
    x += chr[4] + 1;
    y += chr[5];

    if (x > size.x) {
      size.x = x;
    }
    if (y > size.y) {
      size.y = y;
    }
  }
  size.y += font->height;
  return size;
}

void draw_centered_string(char *string, int x, int y, int col, int bg, int padding) {
  coord_t size = string_size(string);
  int xp = x - size.x / 2;
  int yp = y - size.y / 2;
  string_builder_t sb;
  string_builder_init(&sb, xp, yp, col);
  string_builder_append(&sb, string);

  if (bg != -1) {
    rect(xp - padding, yp - padding, size.x + 2 * padding, size.y + 2 * padding, bg);
  }

  print_string(&sb);
  graphics_update(xp - padding, yp - padding, size.x + 2 * padding, size.y + 2 * padding);
}

void string_builder_init(string_builder_t *sb, int x, int y, int color) {
  sb->length = 0;
  sb->color = color;
  sb->x = x;
  sb->y = y;
}

void string_builder_append(string_builder_t *sb, char *s) {
  int i = 0;
  while (s[i] != '\0') {
    sb->buffer[sb->length++] = s[i++];
  }
}

void string_builder_append_int(string_builder_t *sb, int n) {
  if (n == 0) {
    sb->buffer[sb->length++] = '0';
    return;
  }
  char buffer[16];
  int i = 0;
  while (n > 0) {
    buffer[i++] = n % 10 + '0';
    n /= 10;
  }
  while (i > 0) {
    sb->buffer[sb->length++] = buffer[--i];
  }
}

void string_builder_append_byte(string_builder_t *sb, uint8_t b) {
  char buffer[9];
  for (int i = 0; i < 8; i++) {
    buffer[i] = (b & (1 << (7 - i))) ? '1' : '0';
  }
  buffer[8] = '\0';
  string_builder_append(sb, buffer);
}

void print_piece(int x, int y, const int *piece) {
  int i = 0;
  int pos = 0;
  while (piece[i] != 0) {
    int count = piece[i++];
    int color = piece[i++];
    for (int j = 0; j < count; j++) {
      int px = x + pos % 40;
      int py = y + pos / 40;
      pos++;
      int pixel_index = (py * WIDTH + px) * 3;
      if (color < BUFFER[pixel_index]) {
        BUFFER[pixel_index] = color;
      }
      if (color < BUFFER[pixel_index + 1]) {
        BUFFER[pixel_index + 1] = color;
      }
      if (color < BUFFER[pixel_index + 2]) {
        BUFFER[pixel_index + 2] = color;
      }
    }
  }
}

void graphics_init() {
  spi_init();
  wait_msec(100);
  disp_init();
  rect(0, 0, WIDTH, HEIGHT, BACKGROUND);
}

void graphics_update(int x, int y, int w, int h) {
  update(BUFFER, x, y, w, h);
}

const int *get_piece(piece_t piece) {
  switch (piece) {
    case P:
      return white_pawn;
    case N:
      return white_knight;
    case B:
      return white_bishop;
    case R:
      return white_rook;
    case Q:
      return white_queen;
    case K:
      return white_king;
    case p:
      return black_pawn;
    case n:
      return black_knight;
    case b:
      return black_bishop;
    case r:
      return black_rook;
    case q:
      return black_queen;
    case k:
      return black_king;
    default:
      return 0;
  }
}

void draw_state(GameState *state, FixedArray *validmoves) {
  rect(0, 0, WIDTH, HEIGHT, BACKGROUND);
  draw_chess_board(validmoves);
  for (int i = 0; i < 64; i++) {
    int x = i % 8;
    int y = 7 - i / 8;
    int piece = state->board[i];
    if (piece != 16) {
      const int *bitmap = get_piece(piece);
      if (bitmap != 0)
        print_piece(x * 40, y * 40, bitmap);
    }
  }
  string_builder_t sb;
  string_builder_init(&sb, HEIGHT + 10, 10, WHITE);
  string_builder_append(&sb, state->currentPlayer ? "Black" : "White");
  string_builder_append(&sb, " to move\n");
  print_string(&sb);
}