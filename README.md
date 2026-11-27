# kernel-cthulhu

A small x86_64 hobby kernel that boots under QEMU: Multiboot1 entry, long-mode
transition, identity page tables, GDT/TSS, IDT, PIC/PIT, PS/2 keyboard, serial console,
physical frame allocator, heap, cooperative threads, and a serial shell.

**This runs only in QEMU. Never boot it on real hardware.**

## Why this exists

Kernel tutorials often hide the boot protocol and descriptor tables. This project keeps
them visible:

- a 32-bit Multiboot entry that builds page tables and enters long mode;
- explicit GDT/TSS and IDT setup;
- assembly interrupt stubs and a documented context switch;
- a bitmap frame allocator and first-fit kernel heap;
- a round-robin cooperative scheduler;
- serial/VGA output and a polling shell.

## Architecture

```text
Multiboot1 -> 32-bit boot.S -> page tables -> long mode -> kernel_main (C)
                                                      |
       +----------------------+-----------------------+------------------+
       |                      |                       |                  |
   serial/VGA           PMM + heap                GDT/IDT            sched
                                                      |                  |
                                                   PIC/PIT/keyboard   shell
```

Boot flow:

1. QEMU loads the ELF via Multiboot1 and jumps to `_start`.
2. `boot.S` sets a 32-bit stack, records the Multiboot pointer, builds PML4/PDPT/PD
   tables mapping the first 1 GiB with 2 MiB pages, enables PAE and long mode, loads a
   minimal GDT, and far-jumps to 64-bit code.
3. `kernel_main` initializes serial/VGA, the physical frame allocator from the Multiboot
   memory map, the heap, GDT/TSS, IDT, PIC, PIT, keyboard, and the scheduler.
4. Two demo cooperative threads are spawned; the shell runs in the main task.
5. `sti` enables timer and keyboard interrupts; the shell yields cooperatively while
   waiting for input.

### Memory

- Physical frames are 4 KiB and tracked in a 32,768-bit bitmap (128 MiB maximum).
- The first 1 MiB and everything through `kernel_end` are reserved.
- The heap is a 1 MiB static arena with a first-fit free list and coalescing.
- The page tables identity-map the first 1 GiB; there is no higher-half mapping or
  demand paging.

### Interrupts and devices

- 32 exception stubs and 16 IRQ stubs are generated in `isr.S`.
- IRQ0 drives a 100 Hz PIT tick counter; IRQ1 feeds a keyboard ring buffer.
- COM1 is initialized for polling input and output; VGA text output mirrors kernel
  messages.

### Scheduler

- Up to 8 cooperative tasks, each with a 16 KiB heap-allocated stack.
- `context_switch` saves callee-saved registers and switches stacks.
- New tasks start on a prepared frame whose return address is the task entry.
- There is no preemption; demo tasks call `sched_yield`.

## Build

Requirements: x86_64 gcc/binutils, GNU make, and QEMU for running.

```bash
make                 # build bin/kernel-cthulhu.elf
make test-host       # compile and run host-side unit tests
make check-multiboot # verify the Multiboot header section placement
make smoke           # boot in QEMU and wait for the shell banner
make run             # interactive QEMU serial console
```

The kernel is compiled freestanding with `-mno-sse -mno-mmx -mno-80387`, a 16 KiB stack,
and a linker script placing the kernel at 1 MiB. `-lgcc` supplies integer helpers.

### Docker

The image contains the gcc toolchain and QEMU; it builds and smoke-tests the kernel:

```bash
docker build -t kernel-cthulhu .
docker run --rm kernel-cthulhu
```

The container runs unprivileged with TCG (no KVM, no host devices).

## Shell commands

```text
help, echo TEXT, ticks, mem, threads, clear, halt
```

Expected output is **illustrative**; the kernel was not executed during authoring.

```text
kernel-cthulhu booting
memory: total=32768 used=... free=... frames
kernel ready; type help
mini> help
commands: help, echo TEXT, ticks, mem, threads, clear, halt
mini> ticks
ticks=...
```

## Tests

`make test-host` compiles `lib.c`, `pmm.c`, and the test files in a hosted environment:

- bitmap allocation/free and reserved-frame rejection;
- `memset`/`memcpy`/string helpers and `ksnprintf` formatting/truncation;
- ring-buffer wrap, full, empty, and zero-capacity behavior.

Kernel boot and shell behavior are checked only by `make smoke` under QEMU, which was not
run during authoring. No test result is claimed.

## Limitations

- Single CPU; no APIC, SMP, or preemption.
- No user mode, syscalls, virtual memory beyond the identity map, or demand paging.
- No disk, networking, or filesystem.
- Multiboot1 via QEMU `-kernel` only; no GRUB ISO or Limine path.
- The heap is a static 1 MiB arena; no page-backed growth.
- Keyboard scancode set 1 with a minimal ASCII map; no shift/caps handling in the shell.
- Exceptions print the vector and halt; there is no register dump or recovery.

## Future work

- Higher-half kernel and a page-backed heap.
- APIC timer, preemptive scheduling, and SMP boot.
- User mode with syscalls and address-space isolation.
- A block driver and a simple filesystem.
- Better panic output with RIP/CR2 and a stack trace.

## Project status

Initial implementation. Source, tests, scripts, documentation, and container files were
authored without building, booting, or executing the project. CI builds, runs host tests,
and smoke-boots QEMU on push. All output shown is illustrative.

## License

MIT. See [LICENSE](LICENSE).
