.section .text.boot
.global _start

_start:
    // set up the stack
    ldr x0, =_stack_top
    mov sp, x0

    // zero bss section
    ldr x0, =_bss_start
    ldr x1, =_bss_end
.bss_loop:
    cmp x0, x1
    b.ge .bss_done
    str xzr, [x0], #8
    b .bss_loop
.bss_done:

    // enable simd and fp ops
    mrs x0, cpacr_el1
    orr x0, x0, #(0x03 << 20)
    msr cpacr_el1, x0
    isb

    // call main
    mov x0, xzr
    mov x1, xzr
    bl main

    // shut down
    ldr x0, =0x84000008
    hvc #0
