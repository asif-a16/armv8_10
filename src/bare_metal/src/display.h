#define WIDTH 480
#define HEIGHT 320

#include <stdint.h>

#define LCD_CS 0
#define TP_CS 1

typedef struct coord_t {
  uint16_t x;
  uint16_t y;
} coord_t;

void disp_init();
void update(uint8_t *pixels, int x, int y, int w, int h);
char is_touching();
void ili9486_read(uint32_t *rbuffer, uint32_t size_r);
coord_t get_touch_pos();