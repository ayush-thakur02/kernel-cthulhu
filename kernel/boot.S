/* SPDX-License-Identifier: MIT */
.set MB_MAGIC, 0x1BADB002
.set MB_FLAGS, 0x00000003

.section .multiboot, "a"
.align 4
.long MB_MAGIC
.long MB_FLAGS
.long -(MB_MAGIC + MB_FLAGS)

.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:

.align 4096
pml4:
.skip 4096
pdpt:
.skip 4096
pd:
.skip 4096

.section .rodata
.align 8
gdt64:
.quad 0
.quad 0x00af9a000000ffff
.quad 0x00af92000000ffff
gdt64_end:
gdt64_ptr:
.word gdt64_end - gdt64 - 1
.long gdt64

.section .text
.code32
.global _start
_start:
    cli
    mov $stack_top, %esp
    mov %ebx, %esi
    mov $pdpt, %eax
    or $0x3, %eax
    mov %eax, pml4
    mov $pd, %eax
    or $0x3, %eax
    mov %eax, pdpt
    mov $pd, %edi
    mov $0x83, %eax
    mov $0, %ecx
1:
    mov %eax, (%edi)
    add $0x200000, %eax
    add $4, %edi
    inc %ecx
    cmp $512, %ecx
    jne 1b

    mov %cr4, %eax
    or $0x20, %eax
    mov %eax, %cr4

    mov $0xC0000080, %ecx
    rdmsr
    or $0x100, %eax
    wrmsr

    mov %cr0, %eax
    or $0x80000001, %eax
    mov %eax, %cr0

    lgdt gdt64_ptr
    ljmp $0x08, $long_mode

.code64
long_mode:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    mov $stack_top, %rsp
    mov %esi, %edi
    call kernel_main
2:
    cli
    hlt
    jmp 2b

.global gdt_flush
gdt_flush:
    lgdt (%rdi)
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %fs
    mov %ax, %gs
    mov %ax, %ss
    ret

.global idt_flush
idt_flush:
    lidt (%rdi)
    ret

.global tss_flush
tss_flush:
    mov $0x28, %ax
    ltr %ax
    ret
