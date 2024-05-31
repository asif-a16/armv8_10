#include "display.h"

#include "delays.h"
#include "gpio.h"
#include "uart.h"

#define CLK_DIV 8

#define LCD_CSX 8
#define LCD_DAT 10
#define LCD_CLK 11
#define LCD_DCX 24
#define LCD_RST 25

void clk_cycle() {
  wait_cycles(CLK_DIV);
  set_gpio(LCD_CLK, 1);
  wait_cycles(CLK_DIV);
  set_gpio(LCD_CLK, 0); 

  // Current states:
  uart_puts("Current states:\n");
  uart_puts("CSX: ");
  uart_hex(get_gpio(LCD_CSX));
  uart_puts("\n");
  uart_puts("DAT: ");
  uart_hex(get_gpio(LCD_DAT));
  uart_puts("\n");
  uart_puts("CLK: ");
  uart_hex(get_gpio(LCD_CLK));
  uart_puts("\n");
  uart_puts("DCX: ");
  uart_hex(get_gpio(LCD_DCX));
  uart_puts("\n");
  uart_puts("RST: ");
  uart_hex(get_gpio(LCD_RST));
  uart_puts("\n");
}

void disp_init() {

  set_pin_function(LCD_CSX, 1);
  set_pin_function(LCD_DAT, 1);
  set_pin_function(LCD_CLK, 1);
  set_pin_function(LCD_DCX, 1);
  set_pin_function(LCD_RST, 1);

  set_gpio(LCD_CSX, 1);
  set_gpio(LCD_DAT, 0);
  set_gpio(LCD_CLK, 0);
  set_gpio(LCD_DCX, 0);
  set_gpio(LCD_RST, 0);
  wait_cycles(CLK_DIV);

  set_gpio(LCD_RST, 1);
  wait_cycles(CLK_DIV); //gives time to reset
  
}

void init_serial(){ //enters serial mode
  set_gpio(LCD_DCX, 0); // next item will be command
  set_gpio(LCD_CSX, 0); // falling edge on CSX signifies serial interface initialisation
  wait_cycles(CLK_DIV);
}

void write_instr(unsigned int instr) {

  init_serial(); //enter serial mode

  for (int i = 0; i < 8; i++) {

    set_gpio(LCD_DAT, (instr >> (7 - i)) & 1);
    
    set_gpio(LCD_CLK, 1);//alos reads the D/CX on the first time
    wait_cycles(CLK_DIV);
    set_gpio(LCD_CLK, 0);
    wait_cycles(CLK_DIV);
  }

  set_gpio(LCD_CSX, 1);
  wait_cycles(CLK_DIV);
}
