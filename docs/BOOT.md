# kernel-cthulhu boot notes

## 1. Multiboot header

`boot.S` places a 12-byte Multiboot1 header in the `.multiboot` section:

```text
magic    0x1BADB002
flags    0x00000003  (align modules, memory information)
checksum -(magic + flags)
```

The linker script keeps `.multiboot` first inside `.text`, which starts at 1 MiB, so the
header lies inside the first 8 KiB. `scripts/check_multiboot.sh` checks the section
offset.

QEMU is invoked with `-kernel bin/kernel-cthulhu.elf`; it enters the ELF entry point in
32-bit protected mode with `%ebx` pointing at the Multiboot information structure.

## 2. Page tables

Four static page structures live in `.bss`:

```text
PML4[0] -> PDPT[0] -> PD[0..511]
```

Each PD entry is a 2 MiB page (`0x83`: present, writable, huge). The identity map covers
the first 1 GiB, which includes the kernel, the VGA buffer, and early device MMIO.

Long-mode sequence:

1. Load PML4 into `%cr3`.
2. Set `CR4.PAE`.
3. Set `EFER.LME` via MSR `0xC0000080`.
4. Set `CR0.PG` and `CR0.PE`.
5. Load a minimal GDT and `ljmp` to the 64-bit code selector.
6. Reload data segments and set a 64-bit stack.

The C GDT replaces the boot GDT later and adds a TSS descriptor. `tss_flush` loads the
TSS selector.

## 3. GDT and TSS

The C GDT contains:

| Index | Selector | Meaning |
|-------|----------|---------|
| 0 | 0x00 | null |
| 1 | 0x08 | 64-bit kernel code |
| 2 | 0x10 | 64-bit kernel data |
| 3 | 0x18 | user code |
| 4 | 0x20 | user data |
| 5 | 0x28 | TSS low |
| 6 | 0x30 | TSS high |

The TSS is zeroed and its I/O bitmap base is set beyond the limit. No user-mode entry is
provided in this release, so `rsp0` remains zero.

## 4. Interrupts

- 32 exception stubs and 16 IRQ stubs are assembled in `isr.S`.
- Exceptions with CPU error codes do not push a synthetic zero.
- Every stub pushes `(error, vector)` and jumps to `isr_common`.
- `isr_common` saves general-purpose registers in the layout of `Registers`, calls
  `isr_handler`, restores them, drops the error/vector words, and executes `iretq`.
- The PIC is remapped to vectors 32–47. IRQ0 increments a 64-bit tick counter. IRQ1 reads
  scancode set 1 and pushes ASCII characters into a ring buffer. Other IRQs are
  acknowledged and ignored.

Interrupt gates use selector `0x08` and attributes `0x8e`.

## 5. Shell input

The shell polls COM1 and the keyboard ring. It yields to the scheduler when no character
is available. Line editing supports backspace, echo, and a 127-character buffer.

## 6. Boot-time assumptions

- QEMU provides a valid Multiboot information pointer and memory map.
- The kernel fits below the 1 GiB identity map.
- `.bss` is zeroed by the ELF loader.
- No floating-point or SIMD instructions are emitted; the build disables them.
- Only a single CPU is started.

## 7. Debugging

- Serial output is available through `-serial stdio` or a serial file.
- VGA text output mirrors kernel messages.
- A QEMU smoke test boots with `-display none -no-reboot` and looks for the shell banner.
- `make check-multiboot` validates the Multiboot section placement.

## 8. Scope

This is an educational kernel. It deliberately omits user mode, virtual memory beyond
the identity map, SMP, and hardware drivers beyond early serial/keyboard/timer support.
