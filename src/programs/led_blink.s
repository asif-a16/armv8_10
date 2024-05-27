movz w0, #0x40
movz w1, #0x4
movz x2, #0x3f20, lsl #16
str w0, [x2]
str w1, [x2, #28]
and x0, x0, x0