.global _start

_start:
    mov sp, 8192
    bl main
.:
    b .
