.section ".text.boot"
.global _start
_start:
    mrs  x1, mpidr_el1        // which core am I?
    and  x1, x1, #3
    cbnz x1, halt             // only core 0 continues


    // setting a registers
    ldr  x0, =el1_entry // (elr_el2) 1 moved left 31 places
    msr elr_el2, x0

    ldr  x0, =(1 << 31) // (hcr_el2) 1 moved left 31 places
    msr hcr_el2, x0

    ldr x0, = 0x30d00800 // (sctlr_el1) 1 moved left 31 places
    msr sctlr_el1, x0

    ldr  x0, =(1 << 6 | 1 << 7 | 1 << 8 | 1 << 9 | 0b0101) // (spsr_el2)
    msr spsr_el2, x0

    eret
el1_entry:
    ldr  x1, =_start
    mov  sp, x1               // stack grows down from 0x80000

    ldr  x1, =__bss_start     // zero the BSS
    ldr  x2, =__bss_end
1:  cmp  x1, x2
    b.hs 2f
    str  xzr, [x1], #8
    b    1b
2:  bl   kernel_main
halt:
    wfe
    b    halt
