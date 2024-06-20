#include "spi.h"

#include <stdint.h>

#include "delays.h"
#include "gpio.h"

void spi_init(void) {
  set_pin_function(SPI0_CE1_PIN, GPIO_ALT0_FUNC);
  set_pin_function(SPI0_CE0_PIN, GPIO_ALT0_FUNC);
  set_pin_function(SPI0_MISO_PIN, GPIO_ALT0_FUNC);
  set_pin_function(SPI0_MOSI_PIN, GPIO_ALT0_FUNC);
  set_pin_function(SPI0_CLK_PIN, GPIO_ALT0_FUNC);
  gpio_pin_enable(SPI0_CE1_PIN);
  gpio_pin_enable(SPI0_CE0_PIN);
  gpio_pin_enable(SPI0_MISO_PIN);
  gpio_pin_enable(SPI0_MOSI_PIN);
  gpio_pin_enable(SPI0_CLK_PIN);

  // Reset the SPI0 registers
  *SPI0_CS = SPI0_CS_CLEAR_RX | SPI0_CS_CLEAR_TX;
}

void spi_send_recv(uint8_t chip_select, uint8_t *sbuffer, uint8_t *rbuffer, uint32_t size, int dcx) {
  set_gpio(24, dcx);

  *SPI0_CLK = 1 << (chip_select ? 6 : 4);
  *SPI0_CS = (*SPI0_CS & ~SPI0_CS_CS_10 & ~SPI0_CS_CS_01) | chip_select | SPI0_CS_CLEAR_RX |
             SPI0_CS_CLEAR_TX | SPI0_CS_TA;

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