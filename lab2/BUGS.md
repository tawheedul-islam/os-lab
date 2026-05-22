# Bug Report - Lab 2

## Bug 1: Off-by-one in buggy_sum.c
- What: Loop condition was (i <= n) instead of (i < n)
- Found: Using gdb, when i=5, arr[5] accessed out-of-bounds
- Fix: Changed <= to 

## Bug 2: Memory leak in leak.c
- What: malloc(100) was never freed
- Found: Valgrind showed "definitely lost: 100 bytes"
- Fix: Added free(buf) before return

## Bug 3: Use-after-free in uaf.c
- What: Pointer used after free()
- Found: Valgrind showed "Invalid read of size 4"
- Fix: Remove printf after free, or use before free
