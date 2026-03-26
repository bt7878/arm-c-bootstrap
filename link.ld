ENTRY(_start)

MEMORY {
    RAM (rwx) : ORIGIN = 0x40000000, LENGTH = 128M
}

PHDRS {
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS {
    .text : {
        *(.text.boot)
        *(.text*)
        *(.rodata*)
    } > RAM :text

    .data : {
        *(.data*)
    } > RAM :data

    .bss (NOLOAD) : {
        _bss_start = .;
        *(.bss*)
        *(COMMON)
        _bss_end = .;
    } > RAM :data

    .stack (NOLOAD) : {
        . = ALIGN(16);
        . += 0x4000; /* 16 KB */
        _stack_top = .;
    } > RAM :data
}
