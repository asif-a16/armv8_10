SECTIONS
{
    . = 0x80000;  /* Adjust this address as needed */

    .text :
    {
        *(.text)
    }

    .rodata :
    {
        *(.rodata)
    }

    .data : 
    {
        *(.data)
    }

    .bss :
    {
        *(.bss)
        *(COMMON)
    }

    . = ALIGN(4);
    end = .;
}
