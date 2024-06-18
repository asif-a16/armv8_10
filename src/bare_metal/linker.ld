ENTRY(_start)

SECTIONS
{
    /* Start at 0x80000 */
    . = 0x80000;
    __start = .;

    /* Load the boot code */
    __text_start = .;
    .text :
    {
        KEEP(*(.text.boot))
        *(.text)
    }

    . = ALIGN(65536);
    __text_end = .;

    /* Load the data */
    __data_start = .;
    .data :
    {
        *(.data)
    }

    . = ALIGN(65536);
    __data_end = .;

    /* Load the bss */
    __bss_start = .;
    .bss :
    {
        *(.bss)
    }

    . = ALIGN(65536);
    __bss_end = .;

    /* Load the heap and stack */
    __heap_start = .;
    . = . + 0x100000;
    __heap_end = .;
    . = . + 0x100000;
    stack_top = .;
    __end = .;
}