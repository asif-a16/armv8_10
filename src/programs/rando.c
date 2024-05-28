#include <stdint.h>

int main(void) {
    volatile int *pointer = (int *) 0x3f200000;
    *pointer = 0x40;

    volatile int *pointer2 = (int *) 0x3f20001c;
    *pointer2 = 0x4;

    return 0;
}