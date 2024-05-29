#include "delays.h"
#include "gpio.h"

#define CLK_DIV 1200 / 10

#define LCD_DCX 18
#define LCD_RST 22
#define LCD_CSX 24
#define LCD_SPI 19

void write_instr(unsigned int instr) {
  // Set D/C to 0
  gpio[GPIO_GPCLR0] = 1 << 15;
  // Write instruction
  gpio[GPIO_GPFSEL1] = instr;
}

void mem_write(unsigned int* rgb) {
  // Clock divide from 1.2GHz to 10MHz
  wait_cycles(120);
}