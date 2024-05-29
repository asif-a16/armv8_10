.global _start

_start:
    mov x1, 0x80000
    mov sp, x1

    bl main
.:
    b .
