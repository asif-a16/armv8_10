#ifndef EMUKLATE_H
#define EMUKLATE_H

#define NEG 0x8
#define ZRO 0x4
#define CAR 0x2
#define OVF 0x1

#define ZERO_REG 0x1F

#define MEM_SIZE 2097152  // 2 MB

typedef struct {
  long reg[31];
  long zero;
  long pc;
  char pstate;
} state_t;

#endif