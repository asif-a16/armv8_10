	.arch armv8-a
	.file	"led_blink_2.c"
	.text
	.align	2
	.global	main
	.type	main, %function
main:
.LFB0:
	.cfi_startproc
	sub	sp, sp, #32
	.cfi_def_cfa_offset 32
	mov	w0, 64
	str	w0, [sp, 8]
	mov	w0, 4
	str	w0, [sp, 12]
	mov	x0, 1059061760
	str	x0, [sp, 24]
	ldr	x0, [sp, 24]
	ldr	w1, [sp, 8]
	str	w1, [x0]
.L2:
	ldr	x0, [sp, 24]
	add	x0, x0, 28
	mov	x1, x0
	ldr	w0, [sp, 12]
	str	w0, [x1]
	mov	x0, 4194304
	str	x0, [sp, 16]
.L3:
	ldr	x0, [sp, 16]
	sub	x0, x0, #1
	str	x0, [sp, 16]
	ldr	x0, [sp, 16]
	cmp	x0, 0
	beq	.L4
	b	.L3
.L4:
	ldr	x0, [sp, 24]
	add	x0, x0, 40
	mov	x1, x0
	ldr	w0, [sp, 12]
	str	w0, [x1]
	mov	x0, 4194304
	str	x0, [sp, 16]
.L5:
	ldr	x0, [sp, 16]
	sub	x0, x0, #1
	str	x0, [sp, 16]
	ldr	x0, [sp, 16]
	cmp	x0, 0
	beq	.L2
	b	.L5
	.cfi_endproc
.LFE0:
	.size	main, .-main
	.ident	"GCC: (Ubuntu 11.4.0-1ubuntu1~22.04) 11.4.0"
	.section	.note.GNU-stack,"",@progbits
