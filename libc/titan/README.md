# Titan glibc sysdeps port

Target: `x86_64-unknown-titan-gnu` (proposed; configure triplet support still needs to be added and tested).

The kernel currently advertises Titan ABI v1 in:

- `../../kernel/abi/tabi.h`
- `../../kernel/abi/syscalls.h`

These headers are not yet a complete POSIX kernel ABI. In particular, the current syscall dispatcher does not implement the complete syscall surface required by glibc.

Porting work belongs here and in the upstream glibc `sysdeps` tree. Do not copy Linux syscall implementations and silently route them to Titan; each operation must have a documented Titan kernel contract and a tested implementation.

Initial target: static x86_64 executables using a minimal C runtime. Dynamic linking, pthreads/NPTL, signals, and broad POSIX compatibility are later milestones.
