#include "display.h"
#include "delays.h"
#include "gpio.h"

#define CLK_DIV 120

#define LCD_CSX 8
#define LCD_DAT 10
#define LCD_CLK 11
#define LCD_DCX 24

void clk_cycle() {
  wait_cycles(CLK_DIV);
  set_gpio(LCD_CLK, 1);
  wait_cycles(CLK_DIV);
  set_gpio(LCD_CLK, 0);
}

void disp_init() {
  set_pin_function(LCD_CSX, 1);
  set_pin_function(LCD_DAT, 1);
  set_pin_function(LCD_CLK, 1);
  set_pin_function(LCD_DCX, 1);

  set_gpio(LCD_CSX, 1);
  set_gpio(LCD_DAT, 0);
  set_gpio(LCD_CLK, 0);
  set_gpio(LCD_DCX, 0);
}

void write_instr(unsigned int instr) {
  set_gpio(LCD_CSX, 0);
  set_gpio(LCD_DCX, 0);

  for (int i = 0; i < 8; i++) {
    set_gpio(LCD_DAT, (instr >> (7 - i)) & 1);
    clk_cycle();
  }

  set_gpio(LCD_CSX, 1);
}