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

typedef struct string_builder {
  char buffer[256];
  int length;
  int color;
  int x;
  int y;
} string_builder_t;

void print_string(string_builder_t *sb, int chess) {
  char *s = sb->buffer;
  int x = sb->x;
  int y = sb->y;

  sfn_t *font = chess ? (sfn_t *)&_binary_src_chess_sfn_start : (sfn_t *)&_binary_src_font_sfn_start;
  // sfn_t *font = (sfn_t *)&_binary_src_chess_sfn_start;
  uart_hex((unsigned long int)font);
  uart_puts("\n");
  // DEBUG FONT USING uart_puts and uart_hex
  uart_puts("Font magic: ");
  uart_hex(font->magic[0]);
  uart_hex(font->magic[1]);
  uart_hex(font->magic[2]);
  uart_hex(font->magic[3]);
  uart_puts("\n");

  uart_puts("Font charoff: ");
  uart_hex(font->characters_offs);
  uart_puts("\n");

  uart_puts("Font type: ");
  uart_hex(font->type);
  uart_puts("\n");

  uart_puts("Font features: ");
  uart_hex(font->features);
  uart_puts("\n");

  uart_puts("Font width: ");
  uart_hex(font->width);
  uart_puts("\n");

  uart_puts("Font height: ");
  uart_hex(font->height);
  uart_puts("\n");

  unsigned char *ptr, *chr, *frg;
  unsigned int c;
  unsigned long o, p;
  int i, j, k, l, m, n;

  while (sb->length-- > 0) {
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
      x = sb->x;
      continue;
    } else if (c == '\n' || x >= WIDTH - font->width) {
      x = sb->x;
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

void print_piece(int x, int y, int color, char piece) {
  char *string = "ooo";
  string_builder_t sb;
  string_builder_init(&sb, x, y, color);
  string_builder_append(&sb, string);
  print_string(&sb, 1);
}

void draw_terminal() {
  int board_size = (WIDTH < HEIGHT) ? WIDTH : HEIGHT;
  rect(board_size, 0, WIDTH - board_size, HEIGHT, BLACK);

  string_builder_t sb;
  string_builder_init(&sb, board_size + 10, 10, WHITE);
  // string_builder_append(&sb, "Current game:\nBoard size:");
  string_builder_append_int(&sb, (unsigned long int)&_binary_src_font_sfn_start);
  string_builder_append(&sb, "\n");
  uart_puts("Font sfn character offset: ");
  uart_hex(((sfn_t *)&_binary_src_font_sfn_start)->characters_offs);
  string_builder_append_int(&sb, ((sfn_t *)&_binary_src_spacing_sfn_start)->characters_offs);
  string_builder_append(&sb, "\n");
  string_builder_append_int(&sb, (unsigned long int)&_binary_src_chess_sfn_start);
  print_string(&sb, 0);

  // uart_puts("Printing piece\n");
  // print_piece(10, 10, WHITE, 0x6F);
  // uart_puts("Piece printed\n");
  // uart_puts("Piece printed\n");
}

void draw_coord(coord_t coord, int* counter) {
  int board_size = (WIDTH < HEIGHT) ? WIDTH : HEIGHT;
  rect(board_size, 0, WIDTH - board_size, HEIGHT, BLACK);

  string_builder_t sb;
  string_builder_init(&sb, board_size + 10, 10, WHITE);
  string_builder_append(&sb, "X:");
  string_builder_append_int(&sb, coord.x);
  string_builder_append(&sb, "\nY:");
  string_builder_append_int(&sb, coord.y);
  
  string_builder_append(&sb, "\ntouching? - ");
  string_builder_append_int(&sb, is_touching());

  string_builder_append(&sb, "\ncounter: ");
  string_builder_append_int(&sb, *counter);

  print_string(&sb, 0);
  update(BUFFER, board_size, 0, WIDTH - board_size, 70);
}

void graphics_init() {
  disp_init();
  uart_init();

  rect(0, 0, WIDTH, HEIGHT, BACKGROUND);
  draw_chess_board();
  // draw_terminal();
  // print_piece(200, 200, WHITE, 0);
  update(BUFFER, 0, 0, WIDTH, HEIGHT);

  int counter = 0;

  while (1) {
    coord_t pos = get_touch_pos();
    draw_coord(pos,&counter);
    counter++;
  }
}