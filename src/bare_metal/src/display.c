#include <stdbool.h>
#include <stdint.h>

#include "delays.h"
#include "gpio.h"
#include "spi.h"

void send_command(uint16_t command) {
  set_gpio(24, 0);
  wait_msec(100);
  uint8_t cmd[2];
  cmd[0] = command >> 8;
  cmd[1] = command & 0xFF;
  spi_send(0, cmd, 2);
}

void send_data(uint16_t data) {
  set_gpio(24, 1);
  wait_msec(100);
  uint8_t dat[2];
  dat[0] = data >> 8;
  dat[1] = data & 0xFF;
  spi_send(0, dat, 2);
}

void send_pixel(uint8_t r, uint8_t g, uint8_t b) {
  set_gpio(24, 1);
  wait_msec(100);
  uint8_t dat[3];
  dat[0] = r;
  dat[1] = g;
  dat[2] = b;
  spi_send(0, dat, 3);
}

void disp_init() {
  set_pin_function(25, 1);
  set_pin_function(24, 1);

  // Reset the display
  set_gpio(25, 0);
  wait_cycles(100000);
  set_gpio(25, 1);
  wait_cycles(100000);

  // Start initialization sequence
  send_command(0x01);  // Software Reset
  wait_msec(10000);

  send_command(0xC0);  // Power Control 1
  send_data(0x21);     // VRH[5:0]
  wait_msec(10000);

  send_command(0xC1);  // Power Control 2
  send_data(0x11);     // SAP[2:0]; BT[3:0]
  wait_msec(10000);

  send_command(0xC5);  // VCOM Control 1
  send_data(0x3D);     // Contrast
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
  send_data(0x1B);
  wait_msec(10000);

  // send_command(0xB6);  // Display Function Control
  // send_data(0x0A);
  // send_data(0x82);
  // send_data(0x27);
  // send_data(0x00);
  // wait_msec(10000);

  // // Positive Gamma Correction
  // send_command(0xE0);
  // send_data(0x0F);
  // send_data(0x31);
  // send_data(0x2B);
  // send_data(0x0C);
  // send_data(0x0E);
  // send_data(0x08);
  // send_data(0x4E);
  // send_data(0xF1);
  // send_data(0x37);
  // send_data(0x07);
  // send_data(0x10);
  // send_data(0x03);
  // send_data(0x0E);
  // send_data(0x09);
  // send_data(0x00);
  // wait_msec(10000);

  // // Negative Gamma Correction
  // send_command(0xE1);
  // send_data(0x00);
  // send_data(0x0E);
  // send_data(0x14);
  // send_data(0x03);
  // send_data(0x11);
  // send_data(0x07);
  // send_data(0x31);
  // send_data(0xC1);
  // send_data(0x48);
  // send_data(0x08);
  // send_data(0x0F);
  // send_data(0x0C);
  // send_data(0x31);
  // send_data(0x36);
  // send_data(0x0F);
  // wait_msec(10000);

  send_command(0x11);  // Exit Sleep
  wait_cycles(120000);

  send_command(0x29);  // Display ON
  wait_msec(10000);

  send_command(0x2A);  // Column Address Set
  send_data(0x00);
  send_data(0x00);
  send_data(0x01);
  send_data(0xE0);

  send_command(0x2B);  // Page Address Set
  send_data(0x00);
  send_data(0x00);
  send_data(0x01);
  send_data(0x40);

  // Send a green image to the screen:
  uint8_t buf[2];
  int buf_pos = 0;
  send_command(0x2C);  // Memory Write
  for (int i = 0; i < 320 * 240; ++i) {
    // send_pixel(0x00, 0b11111100, 0x00);
    // Add r to end of buf
    buf[buf_pos++] = 0x00;
    if (buf_pos == 2) {
      // spi_send(0, buf, 2);
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
    // Add g to end of buf
    buf[buf_pos++] = 0b11111100;
    if (buf_pos == 2) {
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
    // Add b to end of buf
    buf[buf_pos++] = 0x00;
    if (buf_pos == 2) {
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
  }
  for (int i = 0; i < 320 * 240; ++i) {
    // send_pixel(0x00, 0b11111100, 0x00);
    // Add r to end of buf
    buf[buf_pos++] = 0b11111100;
    if (buf_pos == 2) {
      // spi_send(0, buf, 2);
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
    // Add g to end of buf
    buf[buf_pos++] = 0x00;
    if (buf_pos == 2) {
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
    // Add b to end of buf
    buf[buf_pos++] = 0x00;
    if (buf_pos == 2) {
      send_data(buf[0] << 8 | buf[1]);
      buf_pos = 0;
    }
  }
}