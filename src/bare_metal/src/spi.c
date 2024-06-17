#include "spi.h"

#include <stdint.h>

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

void spi_send_recv(uint8_t chip_select, uint8_t *sbuffer, uint8_t *rbuffer, uint32_t size_w, uint32_t size_r) {
  *SPI0_DLEN = size_w;
  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_CS_10 & ~SPI0_CS_CS_01) | chip_select |
             SPI0_CS_CLEAR_RX | SPI0_CS_CLEAR_TX | SPI0_CS_TA;

  *SPI0_CS &= ~SPI0_CS_REN;

  uint32_t read_count = 0;
  uint32_t write_count = 0;

  while (write_count < size_w && (*SPI0_CS & SPI0_CS_TXD)) {
    if (sbuffer) {
      *SPI0_FIFO = *sbuffer++;
    } else {
      *SPI0_FIFO = 0;
    }
    write_count++;
  }

  *SPI0_CS |= SPI0_CS_REN;

  while (read_count++ < size_r && (*SPI0_CS & SPI0_CS_RXD)) {
    *rbuffer++ = *SPI0_FIFO;
  }

  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_TA);
}

void spi_send(uint8_t chip_select, uint8_t *data, uint32_t size) {
  spi_send_recv(chip_select, data, 0, size, 0);
}

void dummy_read_send(uint8_t chip_select, uint8_t *rbuffer, uint32_t size_r) {
  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_CS_10 & ~SPI0_CS_CS_01) | chip_select |
             SPI0_CS_CLEAR_RX | SPI0_CS_CLEAR_TX | SPI0_CS_TA;

  uint32_t read_count = 0;  
  *SPI0_DLEN = size_r;

  while (read_count < size_r && (*SPI0_CS & SPI0_CS_RXD)) {
    uint32_t data = *SPI0_FIFO;
    if (rbuffer) {
      *rbuffer++ = data;
    }
    read_count++;
  }

  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_TA);
}

uint8_t dummy_read() {
  uint8_t data[1];
  dummy_read_send(1, data, 1);
  return data[0];
}

void dummy_write_send(uint8_t chip_select, uint8_t *sbuffer, uint32_t size_w) {
  *SPI0_DLEN = size_w;
  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_CS_10 & ~SPI0_CS_CS_01) | chip_select |
             SPI0_CS_CLEAR_RX | SPI0_CS_CLEAR_TX | SPI0_CS_TA;

  uint32_t write_count = 0;

  while (write_count < size_w && (*SPI0_CS & SPI0_CS_TXD)) {
    if (sbuffer) {
      *SPI0_FIFO = *sbuffer++;
    } else {
      *SPI0_FIFO = 0;
    }
    write_count++;
  }
  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_TA);
}

void dummy_write(uint8_t command) {
  dummy_write_send(1,&command,1);
}
