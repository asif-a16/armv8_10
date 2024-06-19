#include "spi.h"

#include <stdint.h>

#include "delays.h"
#include "gpio.h"

void spi_init(void) {
  set_pin_function(7, 4);
  set_pin_function(8, 4);
  set_pin_function(9, 4);
  set_pin_function(10, 4);
  set_pin_function(11, 4);
  gpio_pin_enable(7);
  gpio_pin_enable(8);
  gpio_pin_enable(9);
  gpio_pin_enable(10);
  gpio_pin_enable(11);

  // Reset the SPI0 registers
  *SPI0_CS = SPI0_CS_CLEAR_RX | SPI0_CS_CLEAR_TX;
  *SPI0_CLK = 8;  // Set clock divider

  // Set SPI0_CS register: Chip Select 0, Chip Select Polarity low
  *SPI0_CS = SPI0_CS_CS_01;
}

void spi_send_recv(uint8_t chip_select, uint8_t *sbuffer, uint8_t *rbuffer, uint32_t size, int dcx) {
  *SPI0_CLK = chip_select == 0 ? 8 : 256;
  set_gpio(24, dcx);

  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_CS_10 & ~SPI0_CS_CS_01) | chip_select | SPI0_CS_CLEAR_RX |
             SPI0_CS_CLEAR_TX | SPI0_CS_TA;

  if (chip_select) {
    *SPI0_CS |= SPI0_CS_CPHA;
  }

  uint32_t read_count = 0;
  uint32_t write_count = 0;

  while (read_count < size || write_count < size) {
    if (write_count < size && (*SPI0_CS & SPI0_CS_TXD)) {
      if (sbuffer) {
        *SPI0_FIFO = *sbuffer++;
      } else {
        *SPI0_FIFO = 0;
      }
      write_count++;
    }

    if (read_count < size && (*SPI0_CS & SPI0_CS_RXD)) {
      uint32_t data = *SPI0_FIFO;
      if (rbuffer) {
        *rbuffer++ = data;
      }
      read_count++;
    }
  }
  *SPI0_CS &= ~SPI0_CS_TA;
}

void spi_send(uint8_t chip_select, uint8_t *data, uint32_t size, int dcx) {
  spi_send_recv(chip_select, data, 0, size, dcx);
}