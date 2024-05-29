/* Define the memory regions */
MEMORY
{
    rom  (rx) : ORIGIN = 0x00000000, LENGTH = 2048M
    ram (rwx) : ORIGIN = 0x80000000, LENGTH = 8K
}

/* Define the entry point of the program */
ENTRY(_start)

/* Define the sections */
SECTIONS
{
    /* . = 0x80000; */
    /* Start of the text section */
    .text :
    {
        /* This will make the symbol _start point to this location */
        _start = .;

        /* Place all the code here */
        *(.text)

        /* Include read-only data and constants */
        *(.rodata)

        /* Align the section to a 4-byte boundary */
        . = ALIGN(4);
    } > rom

    /* Define the data section */
    .data :
    {
        /* This will make the symbol _data point to this location */
        _data = .;

        /* Place initialized data here */
        *(.data)

        /* Align the section to a 4-byte boundary */
        . = ALIGN(4);
    } > ram AT > rom

    /* Define the BSS section */
    .bss :
    {
        /* This will make the symbol _bss_start point to this location */
        _bss_start = .;

        /* Place uninitialized data here */
        *(.bss)

        /* Align the section to a 4-byte boundary */
        . = ALIGN(4);

        /* This will make the symbol _bss_end point to this location */
        _bss_end = .;
    } > ram

    /* Define the heap section */
    .heap :
    {
        /* This will make the symbol __heap_start point to this location */
        __heap_start = .;

        /* Define heap section */
        *(.heap)

        /* This will make the symbol __heap_end point to this location */
        __heap_end = .;
    } > ram

    /* Define the end of the program */
    . = ALIGN(4);
    _end = .;
}

_bss_size = (_bss_end - _bss_start)>>3;