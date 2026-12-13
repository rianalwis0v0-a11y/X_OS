# Titan Kernel Extension Framework (TKEF)

## Goal
TKEF is a live kernel extension registry. Trusted extension code already resident in kernel memory can register an identity, exports, and callable services while Titan runs. Consumers resolve exports by name and minimum version or invoke registered services.

TKEF is not a kernel-image patcher. It does not rewrite executable kernel text and does not yet load ELF relocatable modules from disk.

## Architecture
1. Kernel extension manager owns extension lifecycle and fixed-size registries.
2. kernel/abi/tkef.h defines the versioned descriptor, handles, capabilities, and export references.
3. Extension code must currently be linked into trusted kernel memory. A future module loader must map and relocate a validated module before registration.
4. A future user-space manager will request privileged load/unload operations through a syscall after module loading, signature verification, and authorization exist.

## ABI v1
- ABI major must match TKEF_ABI_MAJOR.
- Extension, export, and service names are unique in their registries.
- Extensions request explicit capability bits; unknown bits are rejected.
- Export acquisition returns a lease. Consumers must release it after their final use.
- An extension with outstanding export leases or active service calls cannot be unloaded.
- Start and stop callbacks execute outside the registry lock.
- Fixed-size registries avoid heap allocation.

## Security boundary
This is currently a kernel-internal interface, not an interface for arbitrary user processes. Descriptors, callbacks, export addresses, and service callbacks must point to trusted, already-loaded kernel memory. Never pass user-controlled pointers to these APIs.

Before third-party modules are accepted, Titan needs a relocatable module format and loader, executable/read-only page permissions, relocation validation, signed manifests, a trusted key policy, kernel-granted capabilities, safe syscall argument copying, SMP/interrupt-safe synchronization, and dependency tracking.

## Implementation status
Implemented in this first source slice:
- fixed-size extension, export, and service registries;
- extension start/stop lifecycle;
- capability-gated export/service registration and lookup;
- export leases and service-call reference tracking;
- refusal to unload an extension with active references/calls.

Not implemented:
- loading module files from disk;
- ELF relocatable loader or module relocation;
- cryptographic signature verification;
- user-space tkefctl manager;
- syscall or driver-manager integration;
- boot-time extension discovery;
- SMP/interrupt-safe locking and stress tests.

The current tools/build.sh compiles only kernel/core/kernel.c as a single 32-bit object. It does not compile or link the rest of the kernel tree. TKEF is committed as subsystem source/API, but is not yet part of a reproducible full-kernel build.

## Next milestones
1. Add a kernel build manifest and compile/link tkef.c.
2. Add host-side tests for registration, duplicate names, capability denial, export leases, service calls, and unload refusal.
3. Define the .tko module format and implement a bounds-checked ELF64 relocatable loader.
4. Add signature verification and a kernel-owned capability grant policy.
5. Add privileged syscalls and a tkefctl utility.
6. Integrate driver registration after the driver manager has a stable API.
