.global _start

_start:
    ldr x1, =stack_top
    mov sp, x1
    bl main
.:
    b .
