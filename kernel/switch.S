/* SPDX-License-Identifier: MIT */
.section .text
.code64
.global context_switch
/* void context_switch(uint64_t *old_rsp, uint64_t new_rsp) */
context_switch:
    pushq %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    mov %rsp, (%rdi)
    mov %rsi, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret
