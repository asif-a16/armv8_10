movz w0, #0x3f20, lsl #16
movz w1, #64
str w1, [x0]

movz w2, #0x3f20, lsl #16
add w2, w2, #0x20

movz w3, #0x3f20, lsl #16
add w3, w3, #0x28

movz w4, #0x0
movz w5, #0x0

movz w6, #1
orr w7, w5, w6, lsl #6

high_signal:
    add w4, w4, #1
    movz w8, #1
    orr w9, w5, w8, lsl #2
    str w2, [w9]

delay:
    movz w10, #5, lsl #16

delay_loop:
    sub w10, w10, #1
    cmp w10, w10, #0
    b.ne delay_loop

cmp w4, #0
b.eq high_signal

low_signal:
    sub w4, w4, #1
    movz w11, #1
    orr w12, w5, w11, lsl #2
    str w3, [w12]
    b delay
