#include "gpio.h"

#define SYS_TIME_0 ((volatile unsigned int*)(MMIO_BASE + 0x00003004))
#define SYS_TIME_1 ((volatile unsigned int*)(MMIO_BASE + 0x00003008))

void wait_cycles(unsigned int n) {
  if (n)
    while (n--) {
      asm volatile("nop");
    }
}

void wait_msec(unsigned int n) {
  register unsigned long f, t, r;
  asm volatile("mrs %0, cntfrq_el0" : "=r"(f));
  asm volatile("mrs %0, cntpct_el0" : "=r"(t));
  unsigned long i = ((f / 1000) * n) / 1000;
  do {
    asm volatile("mrs %0, cntpct_el0" : "=r"(r));
  } while (r - t < i);
}

unsigned long sys_time() {
  unsigned int h = -1, l;
  h = *SYS_TIME_1;
  l = *SYS_TIME_0;
  if (h != *SYS_TIME_1) {
    h = *SYS_TIME_1;
    l = *SYS_TIME_0;
  }
  return ((unsigned long)h << 32) | l;
}

void wait_msec_st(unsigned int n) {
  unsigned long t = sys_time();
  if (t)
    while (sys_time() - t < n);
}