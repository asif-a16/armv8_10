movz w0, #0x40
movz w1, #0x4
movz x2, #0x3f20, lsl #16
str w0, [x2]

repeat:

str w1, [x2, #28]

movz x30, #0x40, lsl, #0x10
delay_loop_one:
subs x30, x30, #1
b.ne delay_loop_one

str w1, [x2, #40]

movz x30, #0x40, lsl, #0x10
delay_loop_two:
subs x30, x30, #1
b.ne delay_loop_two

b repeat
and x0, x0, x0