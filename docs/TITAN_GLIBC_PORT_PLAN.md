# Titan GNU C Library (glibc) port plan

## Upstream selection

- Project: GNU C Library (glibc)
- Stable baseline: `release/2.44/master`
- Upstream repository: https://sourceware.org/git/glibc.git
- Target architecture: x86_64
- Proposed GNU triplet: `x86_64-unknown-titan-gnu`
- Native kernel ABI: Titan ABI v1 (`kernel/abi/tabi.h`, `kernel/abi/syscalls.h`)

glibc 2.44 is the latest stable release selected for this port. The upstream development branch is not used as the baseline.

## Important status

This repository does **not** yet contain a working glibc port or a complete OS. Fetching upstream glibc is only the first step. The existing `create_titan_compiler.sh` creates a compiler frontend and linker that explicitly report that their backends are not implemented. The current Titan syscall dispatcher exposes only a small subset of the services glibc requires.

Do not describe the result as a completed glibc build, POSIX system, or bootable full OS until the milestones below pass.

## Integration layout

- `third_party/glibc/`: fetched upstream glibc 2.44 source (generated locally; not committed).
- `libc/titan/`: Titan-specific glibc port files and ABI mapping.
- `sysroot/`: target headers, CRT objects, libraries, and linker metadata.
- `build/glibc/`: out-of-tree glibc build directory.

Keep upstream glibc changes out of the kernel tree. Implement Titan-specific behavior in glibc's `sysdeps` hierarchy and keep the upstream baseline reproducible.

## Required port milestones

1. **Toolchain:** real x86_64 cross compiler, assembler, linker, binutils, compiler runtime, and target tuple recognition in GNU config.sub/config.guess.
2. **Process ABI:** define ELF executable loading, initial stack, argc/argv/envp, auxv, TLS, thread-local storage, and process termination semantics.
3. **Syscall ABI:** define stable syscall numbers, register convention, error mapping to errno, and implement the required file, memory, process, signal, time, synchronization, and identity calls.
4. **Kernel services:** implement VM mappings/protection, file descriptors, VFS, pipes, sockets, clocks, futex-like synchronization or an equivalent pthread primitive, signals, and thread creation.
5. **glibc sysdeps:** add Titan startup files, syscall stubs, low-level locking, TLS, setjmp/context support, dynamic-loader support (or explicitly choose static-only first), and target-specific headers.
6. **CRT and linker:** provide `crt1.o`, `crti.o`, `crtn.o`, `libc.so`/static libc, a target linker script, and a working ELF interpreter if dynamic linking is enabled.
7. **Validation:** compile and run C smoke tests on Titan for startup, printf, malloc/free, file I/O, errno, clocks, process exit, and pthreads before claiming compatibility.

## First supported scope

Start with a **static, single-threaded x86_64 C runtime**. Do not enable shared libraries, NPTL, dynamic loading, or claim POSIX completeness until the required kernel interfaces exist and tests pass.

## Build rule

glibc must be built out of tree. Never run its configure or make process inside the upstream source directory. The upstream manual explicitly requires a separate build directory.
