#define BLACK 0x000000
#define WHITE 0xFFFFFF

#define CHESS_BOARD_BLACK 0x8B4513
#define CHESS_BOARD_WHITE 0x95e8da
#define CHESS_BOARD_VALID 0x00FF00
#define BACKGROUND BLACK

#define TEXT_NORMAL WHITE

#define RED(rgb) ((((rgb >> 16) & 0xFF) >> 2) << 2)
#define GREEN(rgb) ((((rgb >> 8) & 0xFF) >> 2) << 2)
#define BLUE(rgb) (((rgb & 0xFF) >> 2) << 2)

#include <stdint.h>

#include "chess_library/chess_lib.h"
#include "display.h"

// This is the font file.
// It may be found by executing the following command:
// aarch64-none-elf-readelf -s src/font_sfn.o -W | grep start
extern volatile unsigned char _binary_src_font_sfn_start;

typedef struct string_builder {
  char buffer[256];
  int length;
  int color;
  int x;
  int y;
} string_builder_t;

void graphics_init();
void graphics_update(int x, int y, int w, int h);
void rect(int x, int y, int w, int h, int color);
void string_builder_init(string_builder_t *sb, int x, int y, int color);
void string_builder_append(string_builder_t *sb, char *str);
void string_builder_append_int(string_builder_t *sb, int num);
void string_builder_append_byte(string_builder_t *sb, uint8_t b);
void print_string(string_builder_t *sb);
coord_t string_size(char *s);
void draw_centered_string(char *string, int x, int y, int col, int bg, int padding);
void draw_state(GameState *state, FixedArray *validmoves);