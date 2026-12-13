# libc

This directory contains the operating-system-specific C library integration.

The intended system C library is upstream GNU glibc 2.44 with a Titan `sysdeps` port. The upstream source is fetched separately by `scripts/fetch_glibc.sh`; it is not copied into the kernel source tree.

See [Titan glibc port plan](../docs/TITAN_GLIBC_PORT_PLAN.md) for the ABI contract, implementation milestones, and current limitations.

**Current state:** upstream source bootstrap and port design only. No Titan-target glibc has been successfully configured, compiled, linked, or run yet.
