#define WIDTH 480
#define HEIGHT 320

#include <stdint.h>

void disp_init();
void update(uint8_t *pixels);
void update_region(uint8_t *pixels, int x, int y, int w, int h);