#include <stdbool.h>
#include <stdint.h>

#include "delays.h"
#include "spi.h"
#include "gpio.h"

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

void disp_init() {
  set_pin_function(25, 1);
  set_pin_function(24, 1);

  // Reset the display
  set_gpio(25, 0);
  wait_cycles(100000);
  set_gpio(25, 1);
  wait_cycles(100000);

  // Start initialization sequence

  // 0x10000f1 0x36 0x04 0x00 0x3c 0x0f 0x8f 0x10000f2 0x18 0xa3 0x12 0x02 0xb2 0x12 0xff 0x10 0x00 0x10000f8 0x21 0x04 0x10000f9 0x00 0x08
  send_command(0xF1);
  send_data(0x36);
  send_data(0x04);
  send_data(0x00);
  send_data(0x3C);
  send_data(0x0F);
  send_data(0x8F);

  send_command(0xF2);
  send_data(0x18);
  send_data(0xA3);
  send_data(0x12);
  send_data(0x02);
  send_data(0xB2);
  send_data(0x12);
  send_data(0xFF);
  send_data(0x10);
  send_data(0x00);

  send_command(0xF8);
  send_data(0x21);
  send_data(0x04);

  send_command(0xF9);
  send_data(0x00);
  send_data(0x08);

  // 0x1000036 0x08 0x10000b4 0x00 0x10000c1 0x41 0x10000c5 0x00 0x91 0x80 0x00 0x10000e0 0x0f 0x1f 0x1c 0x0c 0x0f 0x08 0x48 0x98 0x37 0x0a
  // 0x13 0x04 0x11 0x0d 0x00

  send_command(0x36);
  send_data(0x08);

  send_command(0xB4);
  send_data(0x00);

  send_command(0xC1);
  send_data(0x41);

  send_command(0xC5);
  send_data(0x00);
  send_data(0x91);
  send_data(0x80);
  send_data(0x00);

  send_command(0xE0);
  send_data(0x0F);

  send_data(0x1F);
  send_data(0x1C);
  send_data(0x0C);
  send_data(0x0F);
  send_data(0x08);
  send_data(0x48);
  send_data(0x98);
  send_data(0x37);
  send_data(0x0A);
  send_data(0x13);
  send_data(0x04);
  send_data(0x11);
  send_data(0x0D);
  send_data(0x00);

  // 0x10000e1 0x0f 0x32 0x2e 0x0b 0x0d 0x05 0x47 0x75 0x37 0x06 0x10 0x03 0x24 0x20 0x00 0x100003a 0x55 0x1000011
  // 0x1000036 0x28 0x20000ff 0x1000029

  send_command(0xE1);
  send_data(0x0F);
  send_data(0x32);
  send_data(0x2E);
  send_data(0x0B);
  send_data(0x0D);
  send_data(0x05);
  send_data(0x47);
  send_data(0x75);
  send_data(0x37);
  send_data(0x06);
  send_data(0x10);
  send_data(0x03);
  send_data(0x24);
  send_data(0x20);
  send_data(0x00);

  send_command(0x3A);
  send_data(0x55);

  send_command(0x11);

  send_command(0x36);
  send_data(0x28);

  wait_msec(255000);
  send_command(0x29);

  send_command(0x10);  // Enter Sleep
  wait_msec(10000);

  send_command(0x28);  // Display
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
  send_data(0x48);     // MX, BGR mode
  wait_msec(10000);

  send_command(0x3A);  // Pixel Format Set
  send_data(0x55);     // 16-bit color
  wait_msec(10000);

  send_command(0xB1);  // Frame Rate Control
  send_data(0x00);
  send_data(0x1B);
  wait_msec(10000);

  send_command(0xB6);  // Display Function Control
  send_data(0x0A);
  send_data(0x82);
  send_data(0x27);
  send_data(0x00);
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

  send_command(0x11);  // Exit Sleep
  wait_cycles(120000);

  send_command(0x29);  // Display ON
  wait_msec(10000);

  send_command(0x2B);  // Column Address Set
  send_data(0x00);
  send_data(0x00);
  send_data(0x01);
  send_data(0x3F);

  send_command(0x2A);  // Page Address Set
  send_data(0x00);
  send_data(0x00);
  send_data(0x01);
  send_data(0xE0);

  // Send a green image to the screen:
  send_command(0x2C);  // Memory Write
  for (int i = 0; i < 340 * 480; ++i) {
    send_data(0x07);  // Green
    send_data(0xE0);  // Green
  }
}