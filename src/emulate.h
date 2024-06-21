#ifndef EMUKLATE_H
#define EMUKLATE_H

//defines values shared between operations
#define opc_start 29
#define opc_end 30
#define rn_start 5
#define rn_end 9
#define rd_start 0
#define rd_end 4

#define _64_bit_reg_size 64
#define _32_bit_reg_size 32
#define clock_skip 4 //how much PC increments each cycle

#define end_str_char '\0'
#define dash_char    '-'
#define neg_one_str  "-l"


#define NEG 0x8
#define ZRO 0x4
#define CAR 0x2
#define OVF 0x1

#define ZERO_REG 0x1F

typedef struct {
  long reg[31];
  long zero;
  long pc;
  char pstate;
} state_t;

#endif