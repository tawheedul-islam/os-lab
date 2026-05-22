# Lab Reflection

## Hardest Concept
Race conditions were the hardest to understand. The counter++ looks like
one operation but it is actually three machine instructions (load, add, store).
When two threads interleave, data is lost.

## Unexpected Insight
The pipe implementation was surprising. Writing ls | wc -l in C showed
that the shell pipe operator is just dup2() + fork() + exec(). It made
the shell feel less magical.

## Future Projects
I want to try implementing a simple memory allocator and explore how
malloc() works internally using mmap() and sbrk().
