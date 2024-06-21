#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define WIDTH 480
#define HEIGHT 320
#define SQUARE_SIZE ((WIDTH < HEIGHT) ? WIDTH / 8 : HEIGHT / 8)

#define LCD_CS 0
#define TP_CS 1

typedef struct coord_t {
  uint16_t x;
  uint16_t y;
} coord_t;

void disp_init();
void update(uint8_t *pixels, int x, int y, int w, int h);
char is_touching();
coord_t get_touch_pos();

#endif