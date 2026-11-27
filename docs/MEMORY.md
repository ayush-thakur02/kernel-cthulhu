# kernel-cthulhu memory notes

## 1. Physical frame allocator

`pmm.c` tracks 4 KiB frames with a bitmap of 32,768 bits (128 MiB maximum):

```text
frame_is_used(n) = bitmap[n / 8] & (1 << (n % 8))
```

At boot, `pmm_init` computes the total frames from the Multiboot upper-memory field and
reserves everything through `kernel_end` (rounded up to a frame). Frame 0 is always
reserved, so an allocation failure can return `0`.

`pmm_alloc_frame` scans from `reserved_frames` and returns a physical address.
`pmm_free_frame` rejects unaligned addresses, reserved frames, out-of-range frames, and
double frees.

Host tests use `pmm_reset(total_frames, used_frames)` to exercise the same bitmap without
a Multiboot environment.

## 2. Heap

The kernel heap is a 1 MiB static arena, aligned to 16 bytes. It uses a singly linked
list of block headers:

```text
struct HeapBlock { size, used, next }
```

`kmalloc` rounds the request up to 16 bytes, finds the first free block large enough, and
splits it when the remainder can hold a header plus one aligned allocation. `kfree` marks
the block free and coalesces adjacent free blocks. `heap_used` sums live block sizes.

Because the heap is static, it does not grow by allocating frames; exhausting it returns
`NULL`.

## 3. Ring buffer

The keyboard driver uses a fixed-capacity ring:

```text
head  next write position
tail  next read position
count current occupancy
```

`ring_push` fails when full; `ring_pop` fails when empty. Capacity zero is rejected
defensively in both operations.

## 4. Stacks

- Boot stack: 16 KiB in `.bss`, used in 32-bit mode and as the initial 64-bit stack.
- Kernel main task: uses the same boot stack.
- Spawned tasks: each receives a 16 KiB heap allocation.

The context switch saves callee-saved registers and switches `%rsp`. A new task's initial
frame contains six zeroed callee-saved registers, the task entry address, and a
`task_exit` return address. The stack is positioned so the task entry sees the expected
SysV alignment.

## 5. Address space

Only the first 1 GiB is identity-mapped with 2 MiB pages. Kernel code, data, `.bss`,
VGA memory, and device MMIO all live in this range. There is no higher-half mapping, user
address space, or demand paging.

## 6. Limits

- 128 MiB of physical memory tracking.
- 1 MiB static heap.
- 8 tasks, 16 KiB stack each.
- No swapping, paging to disk, or memory protection between kernel components.
