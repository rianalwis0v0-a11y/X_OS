# Titan Kernel Modularity and Extension Policy

## Design goal

Titan is designed as a modular kernel. Major subsystems should expose stable,
versioned interfaces and permit alternative implementations where replacing
the implementation does not violate fundamental execution or security
invariants. The goal is configurability, not unrestricted mutation of kernel
memory.

## Modularity levels

1. Build-time selectable: build an image with different implementations.
2. Boot-time selectable: choose a compatible implementation before dependents start.
3. Runtime replaceable: detach consumers, drain in-flight operations, validate
   the new provider, then switch implementations.
4. Runtime loadable extension: load, validate, relocate, authorize, and register
   trusted module code through TKEF.

A subsystem may support one or more levels. An interface alone does not make
runtime replacement safe.

## Subsystems targeted for modularity

| Subsystem | Intended extension point | Initial replacement policy |
| --- | --- | --- |
| HAL | Platform operation providers | Boot-time selection |
| Device manager | Bus and device providers | Runtime registration |
| Drivers | Driver interfaces | Runtime registration |
| VFS | Filesystem and block providers | Runtime registration |
| Networking | Link, transport, and protocol providers | Runtime registration |
| Scheduler | Scheduling policy provider | Boot-time; runtime only with task migration |
| Memory manager | Allocator and paging policy interfaces | Boot-time; core invariants remain trusted |
| IPC | Transport/provider interfaces | Runtime registration |
| Security | Policy providers | Boot-time; fail-closed transitions |
| System calls | Versioned syscall/service tables | Additive, ABI-governed registration |
| Power management | Platform power providers | Boot-time selection |

These are architectural targets, not claims that all interfaces or loaders
already exist.

## Trusted foundation

The following mechanisms remain part of the trusted kernel foundation:
- CPU privilege transitions and exception entry/exit;
- page-table ownership and memory protection enforcement;
- interrupt entry/exit and synchronization primitives;
- module validation, relocation bounds checking, and lifetime tracking;
- enforcement of capability and access-control decisions.

These mechanisms may have architecture-specific implementations, but
extensions must not bypass their invariants.

## Failure and responsibility model

Titan distinguishes compatible validated extensions, explicitly enabled
experimental extensions, incompatible extensions rejected before activation,
and faulty extensions that crash or corrupt the kernel.

Operators may opt into experimental or unsafe extensions and accept the risk.
Titan should still check ABI compatibility, validate module bounds and memory
permissions, track dependencies, and refuse unsafe unloads. A disclaimer is
not a substitute for engineering safeguards.

Kernel-mode code is highly privileged. A faulty or malicious extension may
crash or compromise the entire system; isolation is not guaranteed without a
real protection boundary.

## TKEF integration requirements

TKEF currently registers trusted code already resident in kernel memory.
Before it can load third-party TKO module files, Titan needs:
- a defined module container and ABI policy;
- a bounds-checked relocatable object loader;
- W^X memory permissions and relocation validation;
- signed module manifests and a trusted-key policy;
- kernel-granted capabilities, not self-granted descriptor bits;
- dependency tracking and safe quiescence/unload;
- SMP- and interrupt-safe synchronization;
- a privileged loader interface with safe user-pointer handling.

## Current implementation status

- TKEF source/API and host-side tests exist.
- The HAL directory and provider ABI header are being introduced as
  architecture scaffolding.
- The HAL header is an interface contract, not a functioning provider registry
  or hardware implementation.
- No complete TKO loader exists.
- The current kernel build path does not prove that every subsystem is
  compiled and linked into a bootable image.

## Recommended implementation order

1. Establish the HAL provider ABI and a PC/QEMU backend.
2. Implement provider registration, validation, and boot-time selection.
3. Integrate HAL into CPU, interrupt, timer, and device initialization.
4. Add a reproducible full-kernel build and boot tests.
5. Extend TKEF with module loading, dependency tracking, and authorization.
6. Convert other subsystems to provider interfaces one at a time, with tests.
