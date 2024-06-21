#include "display.h"

#include <stdbool.h>
#include <stdint.h>

#include "delays.h"
#include "gpio.h"
#include "spi.h"

void send_command(uint16_t command) {
  uint8_t cmd[2];
  cmd[0] = command >> 8;
  cmd[1] = command & 0xFF;
  spi_send(LCD_CS, cmd, 2, 0);
}

void send_data(uint16_t data) {
  uint8_t dat[2];
  dat[0] = data >> 8;
  dat[1] = data & 0xFF;
  spi_send(LCD_CS, dat, 2, 1);
}

void ili9486_read(uint8_t *rbuffer, uint32_t size_r) {
  uint8_t cmd[2];
  cmd[0] = 0x0;
  cmd[1] = 0x0C;
  spi_send_recv(LCD_CS, cmd, &rbuffer[0], 2, 0);
  cmd[0] = 0;
  cmd[1] = 0;
  spi_send_recv(LCD_CS, cmd, &rbuffer[1], 2, 1);
  spi_send_recv(LCD_CS, cmd, &rbuffer[2], 2, 1);
}

void disp_init() {
  set_pin_function(25, 1);
  set_pin_function(24, 1);
  set_pin_function(17, 0);

  // Reset the display
  set_gpio(25, 0);
  wait_cycles(100000);
  set_gpio(25, 1);
  wait_cycles(100000);

  // Start initialization sequence
  send_command(0x01);  // Software Reset
  wait_msec(10000);

  send_command(0xC1);  // Power Control 2
  send_data(0x70);     // SAP[2:0]; BT[3:0]
  send_data(0x01);
  wait_msec(10000);

  send_command(0xC5);  // VCOM Control 1
  send_data(0x00);     // Contrast
  send_data(0x20);
  wait_msec(10000);

  send_command(0x36);  // Memory Access Control
  send_data(0b11111000);
  wait_msec(10000);

  send_command(0x3A);     // Pixel Format Set
  send_data(0b01100110);  // 18-bit color
  wait_msec(10000);

  send_command(0xB1);  // Frame Rate Control
  send_data(0x00);
  send_data(0x1E);
  wait_msec(10000);

  // Positive Gamma Correction
  send_command(0xE0);
  send_data(0x0F);
  send_data(0x31);
  send_data(0x2B);
  send_data(0x0C);
  send_data(0x0E);
  send_data(0x08);
  send_data(0x4E);
  send_data(0xF1);
  send_data(0x37);
  send_data(0x07);
  send_data(0x10);
  send_data(0x03);
  send_data(0x0E);
  send_data(0x09);
  send_data(0x00);
  wait_msec(10000);

  // Negative Gamma Correction
  send_command(0xE1);
  send_data(0x00);
  send_data(0x0E);
  send_data(0x14);
  send_data(0x03);
  send_data(0x11);
  send_data(0x07);
  send_data(0x31);
  send_data(0xC1);
  send_data(0x48);
  send_data(0x08);
  send_data(0x0F);
  send_data(0x0C);
  send_data(0x31);
  send_data(0x36);
  send_data(0x0F);
  wait_msec(10000);

  send_command(0xB4);
  send_data(0x01);

  send_command(0x11);  // Exit Sleep
  wait_cycles(120000);

  send_command(0x29);  // Display ON
  wait_msec(10000);
}

void update(uint8_t *pixels, int x, int y, int w, int h) {
  // Round up the width to ensure we can send two pixels at a time.
  if (w % 2 != 0) {
    w++;
  }

  // Set start and end column
  send_command(0x2A);
  send_data(x >> 8);
  send_data(x & 0xFF);
  send_data((x + w - 1) >> 8);
  send_data((x + w - 1) & 0xFF);

  // Set start and end row
  send_command(0x2B);
  send_data(y >> 8);
  send_data(y & 0xFF);
  send_data((y + h - 1) >> 8);
  send_data((y + h - 1) & 0xFF);

  // Send the data!
  uint8_t buffer[2];
  send_command(0x2C);
  for (int sy = 0; sy < h; sy++) {
    for (int sx = 0; sx < w; sx += 2) {
      int px = x + sx;
      int py = y + sy;
      int pixel_index = (py * WIDTH + px) * 3;
      buffer[0] = pixels[pixel_index + 0];
      buffer[1] = pixels[pixel_index + 1];
      spi_send(LCD_CS, buffer, 2, 1);
      buffer[0] = pixels[pixel_index + 2];
      buffer[1] = pixels[pixel_index + 3];
      spi_send(LCD_CS, buffer, 2, 1);
      buffer[0] = pixels[pixel_index + 4];
      buffer[1] = pixels[pixel_index + 5];
      spi_send(LCD_CS, buffer, 2, 1);
    }
  }
}

char is_touching() {
  return !get_gpio(17);
}

uint16_t get_touch_axis(uint8_t command) {
  uint8_t data[3] = {0xFF, 0xFF, 0xFF};
  uint8_t cmd[1] = {command};
  spi_send_recv(TP_CS, cmd, data, 3, 3);
  return (data[1] << 5 | data[2] >> 3) & 0xFFF;
}

#define X_MIN 200
#define X_MAX 3800
#define Y_MIN 200
#define Y_MAX 3800

#define TP_READ_X 0b10010000
#define TP_READ_Y 0b11010000

uint64_t map(uint64_t x, uint64_t in_min, uint64_t in_max, uint64_t out_min, uint64_t out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

coord_t get_touch_pos() {
  coord_t pos;
  uint64_t x = (uint64_t)get_touch_axis(TP_READ_X);
  uint64_t y = (uint64_t)get_touch_axis(TP_READ_Y);

  pos.x = map(x, X_MIN, X_MAX, 0, WIDTH);
  pos.y =  HEIGHT - map(y, Y_MIN, Y_MAX, 0, HEIGHT);

  return pos;
}
// coord_t get_touch_pos() {
//   coord_t pos;
//   pos.x = HEIGHT;
//   pos.y = HEIGHT;
//   if (is_touching()) {
//     uint64_t x = (uint64_t)get_touch_axis(TP_READ_X);
//     pos.x = map(x, X_MIN, X_MAX, 0, WIDTH);
//   }
//   if (is_touching()) {
//     uint64_t y = (uint64_t)get_touch_axis(TP_READ_Y);
//     pos.y =  HEIGHT - map(y, Y_MIN, Y_MAX, 0, HEIGHT);
//   }

//   return pos;
// }