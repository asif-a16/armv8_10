#include <stdint.h>

#ifndef SPI_H
#define SPI_H

// Define the base address for the peripheral registers
#define PERIPHERAL_BASE 0x3F000000

// Define the SPI0 register addresses
#define SPI0_BASE (PERIPHERAL_BASE + 0x204000)

#define SPI0_CS ((volatile uint32_t *)(SPI0_BASE + 0x00))
#define SPI0_FIFO ((volatile uint32_t *)(SPI0_BASE + 0x04))
#define SPI0_CLK ((volatile uint32_t *)(SPI0_BASE + 0x08))
#define SPI0_DLEN ((volatile uint32_t *)(SPI0_BASE + 0x0C))
#define SPI0_LTOH ((volatile uint32_t *)(SPI0_BASE + 0x10))
#define SPI0_DC ((volatile uint32_t *)(SPI0_BASE + 0x14))

// SPI pins
#define GPIO_ALT0_FUNC 4
#define SPI0_CE1_PIN 7
#define SPI0_CE0_PIN 8
#define SPI0_MISO_PIN 9
#define SPI0_MOSI_PIN 10
#define SPI0_CLK_PIN 11

// SPI0_CS register bits
#define SPI0_CS_LEN_LONG 0x02000000
#define SPI0_CS_DMA_LEN  0x01000000
#define SPI0_CS_CSPOL2   0x00800000
#define SPI0_CS_CSPOL1   0x00400000
#define SPI0_CS_CSPOL0   0x00200000
#define SPI0_CS_RXF      0x00100000
#define SPI0_CS_RXR      0x00080000
#define SPI0_CS_TXD      0x00040000
#define SPI0_CS_RXD      0x00020000
#define SPI0_CS_DONE     0x00010000
#define SPI0_CS_LEN      0x00002000
#define SPI0_CS_REN      0x00001000
#define SPI0_CS_ADCS     0x00000800
#define SPI0_CS_INTR     0x00000400
#define SPI0_CS_INTD     0x00000200
#define SPI0_CS_DMAEN    0x00000100
#define SPI0_CS_TA       0x00000080
#define SPI0_CS_CSPOL    0x00000040
#define SPI0_CS_CLEAR_RX 0x00000020
#define SPI0_CS_CLEAR_TX 0x00000010
#define SPI0_CS_CPOL     0x00000008
#define SPI0_CS_CPHA     0x00000004
#define SPI0_CS_CS_10    0x00000002
#define SPI0_CS_CS_01    0x00000001
#define SPI0_CS_CS       0x00000003

void spi_init(void);
void spi_send(uint8_t chip_select, uint8_t *data, uint32_t size, int dcx);
void spi_send_recv(uint8_t chip_select, uint8_t *sbuffer, uint8_t *rbuffer, uint32_t size, int dcx);
// void dummy_write(uint8_t command);
// uint8_t dummy_read();
#endif