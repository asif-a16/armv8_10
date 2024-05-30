.global _start

_start:
    mov sp, 0x200000
    bl main
.:
    b .
