#define BLACK 0x000000
#define WHITE 0xFFFFFF

#define CHESS_BOARD_BLACK 0x8B4513
#define CHESS_BOARD_WHITE 0x95e8da
#define BACKGROUND BLACK

#define TEXT_NORMAL WHITE

#define RED(rgb) ((((rgb >> 16) & 0xFF) >> 2) << 2)
#define GREEN(rgb) ((((rgb >> 8) & 0xFF) >> 2) << 2)
#define BLUE(rgb) (((rgb & 0xFF) >> 2) << 2)

// This is the font file.
// It may be found by executing the following command:
// aarch64-none-elf-readelf -s src/font_sfn.o -W | grep start
extern volatile unsigned char _binary_src_font_sfn_start;
extern volatile unsigned char _binary_src_spacing_sfn_start;
extern volatile unsigned char _binary_src_chess_sfn_start;

void graphics_init();
void graphics_refresh();