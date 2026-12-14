# Project Sitrep — Safeheap

**Assessment date:** 2026-12-14  
**Branch:** `dev`  
**HEAD:** `0f0a11d` — “Relocated fragment_malloc to module”  
**Overall status:** 🔴 **Pre-alpha / not buildable**

## Executive Summary

| Area | Status | Assessment |
|---|---|---|
| Source implementation | 🔴 Critical | Core allocation and object-management paths contain significant memory-safety defects |
| Build | 🔴 Failed | Clean CMake build fails due to cyclic header dependencies |
| Tests | 🔴 Not verified | Test suite cannot currently compile or execute |
| CI configuration | 🟠 At risk | Platform matrix and dependencies are incomplete or fragile |
| Documentation | 🟡 Partial | Architecture and intended features are documented, but implementation state is overstated |
| Repository state | 🟢 Clean tracked state | Branch matches `origin/dev`; only pre-existing untracked files remain |

Safeheap should remain explicitly classified as experimental. It is not suitable for testing, integration, or production use until the build, memory lifecycle, and test suite are stabilized.

---

## Repository State

| Item | Value |
|---|---|
| Remote | `lumiwyou/safeheap` |
| Active branch | `dev` |
| Branch divergence | 0 commits ahead / 0 behind `origin/dev` |
| HEAD commit | `0f0a11d4619446548d851890b666034cfc791c10` |
| Primary language | C17 |
| License | GPL-3.0 |
| Tracked source lines | Approximately 814 |
| Build system | CMake |
| Test framework | CUnit |
| CI platforms | Ubuntu GCC/Clang and Windows MSVC planned |

### Worktree

Tracked files are unchanged. Existing untracked items include:

- `.devcontainer/devcontainer-lock.json`
- `CTestTestfile.cmake`
- `docs/2026/`

No validation build artifacts were retained.

---

## Component Overview

| Component | Purpose | Current Assessment |
|---|---|---|
| `safeheap.h` | Public umbrella header | Header structure is present, but depends on currently broken includes |
| `interface/allocate/` | `sfp_malloc`, `sfp_calloc`, `sfp_realloc`, `sfp_free` | API defined; implementation incomplete and unsafe |
| `core/secure/object/` | Secure-object context creation, lookup, update, deletion | Central lifecycle logic is present but critically incomplete |
| `core/memory/` | Memory-unit tracking | Allocation logic exists, but has reallocation and indexing defects |
| `core/secure/fragmentation/` | Fragment allocation | Implemented partially; count calculation and allocation behavior are unreliable |
| `core/secure/wiping/` | Data overwrite during destruction | Implemented but configuration and lifecycle behavior are incomplete |
| `core/secure/encryption/` | Encryption configuration types | Header-only placeholder |
| `core/secure/noising/` | Side-channel noise mitigation | Header-only placeholder |
| `tests/test.c` | CUnit secure-object CRUD test | Minimal coverage; does not reach allocation or security behavior |
| `CMakeLists.txt` | Build and test registration | Clear structure, but circular dependencies prevent compilation |
| `build.yml` | Multi-platform CI | Matrix is configured, but not currently evidence of passing builds |
| `README.md` | Project overview and usage | Useful intent and architecture, but implementation status is ambiguous |

---

## Build and Test Status

A clean Linux CMake configuration and build were attempted:

- **Configure:** Passed
- **Compile:** Failed
- **CTest:** Not reached
- **Failure location:** Header dependency chain involving fragmentation and secure-object types
- **Primary errors:**  
  - `SecureHandle` is unknown  
  - `SecureObjectScheme` is unknown  
  - Circular header dependencies between `secure.h`, `object.h`, and `fragmentation.h`

The test executable is therefore not currently runnable.

---

## Critical Findings

| Priority | Finding | Impact | Recommended Action |
|---|---|---|---|
| P0 | Circular header definitions | Library does not compile | Separate public and internal types; introduce forward declarations and minimal include dependencies |
| P0 | Incomplete object deletion | UAF/double-free risk | Rewrite create, lookup, update, and deletion around one audited ownership model |
| P0 | Fragment memory-unit indexing | Likely out-of-bounds writes | Fix allocation sizing and increment/index ordering |
| P0 | Reallocation is unimplemented | Public API contract is broken | Implement resize semantics or temporarily remove it |
| P0 | Wiping/freeing duplicates ownership | Double-free and use-after-free risk | Define a single owner for each allocation and wipe path |
| P1 | Security schemes are mostly placeholders | Claims exceed implementation | Mark encryption, noising, hashing, and key storage as incomplete |
| P1 | Test is not a proper CRUD verification | False confidence | Add success, failure, resize, free, and memory-safety cases |
| P1 | CMake minimum is version 3.31.6 | May exclude standard environments | Lower the minimum to a verified version or document the requirement |
| P1 | CI triggers only `main` | `dev` changes may lack automatic validation | Add `dev` to push and pull-request branch filters |
| P2 | Uninitialized scheme fields | Different grades receive inconsistent behavior | Complete each scheme initialization or centralize defaults |
| P2 | Argument-level test bug | Test may encode wrong sensitivity/size values | Correct test calls and add compile-time interface checks |

---

## Implementation Risk Notes

### Allocation lifecycle

`object.c` needs immediate review:

- Allocates the context and UDB without consistently checking allocation failures.
- Deletion does not appear to remove or null the table entry.
- The UDB and memory units have overlapping ownership.
- `update_secure_object()` is empty.
- `find_empty_context()` only finds null entries, but deletion may not establish such entries.

### Fragmentation

`fragmentation.c` uses a suspicious fragment-count expression:

- Division and addition precedence may not produce the intended count.
- Fragment size may be zero.
- Allocation count and remainder handling are not represented clearly.
- Last fragment lengths are not derived safely.

### Memory-unit tracking

`memory.c` increments `memory_unit_count` during `realloc()` argument evaluation and then writes at an index based on the post-increment value. This is likely to skip the first slot or write out of bounds.

### Test coverage

`tests/test.c` covers only secure-object table creation/deletion across three grades and one size loop. It does not verify:

- Allocation failure
- `calloc` zero initialization
- `realloc` behavior
- Fragment contents
- Wiping
- Invalid handles
- Double-free behavior
- Memory leaks
- Data preservation
- Thread safety
- Fragment reconstruction

---

## Recommendations

### Immediate

1. Make the repository compile as the first release gate.
2. Define explicit ownership and lifetime rules for contexts, UDBs, and memory units.
3. Remove and rewrite unsafe `realloc`, free, and deletion paths.
4. Run AddressSanitizer and UndefinedBehaviorSanitizer.
5. Add an allocation-failure policy and propagate it through public APIs.
6. Make tests independent of CUnit where possible, or install CUnit correctly in CMake.

### Short-term

1. Stabilize `sfp_malloc`, `sfp_calloc`, `sfp_realloc`, and `sfp_free`.
2. Implement fragment allocation and reconstruction as one coherent subsystem.
3. Implement wiping only after memory ownership is proven correct.
4. Add unit tests for every public API and critical internal function.
5. Add warnings (`-Wall -Wextra -Wpedantic`) and treat warnings as errors.
6. Clarify and enforce the security-scheme configuration model.

### Before Calling It Alpha

1. Complete or explicitly remove encryption/noising/ hashing/key-storage claims.
2. Define a threat model and explicitly document protections and attack surfaces.
3. Publish portability guarantees for POSIX and Windows.
4. Add a supported API stability policy.
5. Configure and verify external CI on both `dev` and `main`.
6. Perform independent memory-safety and security review.

---

## Verdict

**Current phase:** Early pre-alpha.

**Confidence:** Low.

**Recommended disposition:** Continue development, but do not use or advertise this library outside controlled development environments until the build and memory lifecycle are demonstrably corrected.

The project has a clear architectural direction and a useful component layout, but implementation maturity is substantially below the feature-level presentation in the README.