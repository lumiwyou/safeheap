# Safeheap Roadmap

**Document status:** Draft  
**Current project phase:** Pre-alpha  
**Primary objective:** Establish a correct, portable, and maintainable memory-management foundation before implementing or advertising additional security schemes.

## Delivery Principles

1. Correctness before feature expansion.
2. One owner for each allocated object and memory unit.
3. Every public API has failure, lifetime, and invalid-input semantics.
4. Build and test gates must pass before a release is classified as alpha or beta.
5. Security claims must describe implemented behavior only.

## Target Release Sequence

| Milestone | Goal | Target |
|---|---|---|
| Foundation | Compile, test, and establish stable memory lifecycles | 2027 Q1 |
| Alpha | Provide a deliberately limited, usable allocation API | 2027 Q2 |
| Beta | Complete core security behavior and cross-platform validation | 2027 Q3 |
| 1.0 | Documented, supported API with independent security review | 2027 Q4 |

Dates are planning targets rather than commitments.

---

## Phase 0 — Stabilization

**Priority:** P0  
**Exit criterion:** A clean CMake build and test run succeed on at least one supported Linux compiler.

| Work item | Deliverable | Exit criteria |
|---|---|---|
| Repair header dependencies | Unambiguous public and internal type boundaries | A clean build succeeds without circular include failures |
| Define type ownership | Forward declarations, public headers, and internal headers | One canonical definition of `SecureHandle`, `Sensitivity`, and context types |
| Correct CMake targets | Predictable static-library and test targets | Configuration, build, and CTest commands succeed from a fresh directory |
| Establish compiler policy | Documented C standard and warning baseline | GNU and supported CI builds enable a common warning baseline |
| Lower or document CMake requirements | Reproducible local setup | Requirements are matched to tested CMake versions |

### Recommended implementation order

1. Add a public API header that does not expose internal implementation types unnecessarily.
2. Break circular dependencies by moving type declarations into a stable public header or forward-declaration header.
3. Add include-what-you-use discipline to source and test files.
4. Replace relative include assumptions with explicit, tested CMake include paths.
5. Record the first passing build command in project documentation.

---

## Phase 1 — Memory Correctness

**Priority:** P0  
**Exit criterion:** Public allocation APIs pass sanitizer-backed lifecycle tests.

| Work item | Deliverable | Exit criteria |
|---|---|---|
| Define allocation ownership | Documented context/UDB/memory-unit ownership model | Every allocation is owned by exactly one context |
| Rewrite secure-object CRUD | Correct create, lookup, update, and delete behavior | No stale table entries or use-after-free in lifecycle tests |
| Implement allocation failure handling | Consistent null and error behavior | Allocation failures are propagated without dereferences |
| Implement `sfp_realloc` | Correct resize semantics | Size growth, size reduction, and invalid handles are covered |
| Rewrite memory-unit tracking | Correct insertion, lookup, resizing, and removal | No skipped slots or out-of-bounds writes |
| Correct free and wipe sequencing | Single, deterministic destruction path | No double-free, leak, or stale context after free |

### Required public API behavior

| API | Required behavior |
|---|---|
| `sfp_malloc(size, grade)` | Returns null on failure; creates a context for a live allocation |
| `sfp_calloc(num, size, grade)` | Zeroes allocation; detects multiplication overflow; returns null on failure |
| `sfp_realloc(handle, size)` | Preserves data within the resized range; maintains context metadata |
| `sfp_free(handle)` | Rejects invalid handles safely; frees data and context exactly once |

### Required tests

- Successful and failed allocations.
- `calloc` overflow and zero-length cases.
- Reallocation growth and shrinkage.
- Free, invalid-free, and double-free behavior.
- Stale context lookup after deletion.
- AddressSanitizer and UndefinedBehaviorSanitizer passes.
- Leak detection on success and failure paths.

---

## Phase 2 — Core Fragmentation and Wiping

**Priority:** P0/P1  
**Exit criterion:** Fragmentation and wiping operate only after the allocation model is stable.

| Work item | Deliverable | Exit criteria |
|---|---|---|
| Define fragmentation model | Documented fragment layout and remainder behavior | Layout is deterministic and reversible |
| Implement fragment counting | Correct total size and remainder calculation | Every byte is represented exactly once |
| Implement fragment lifecycle | Allocation and release of each memory unit | Tests pass with all supported fragment sizes |
| Implement fragmentation reconstruction | Internal read/write access to the secure object | Fragmented data round-trips without loss |
| Harden wiping | Correct overwrite patterns and ranges | Wiping behavior is bounded and testable |
| Optimize wiping | Avoid redundant loops and accidental invalid writes | Repeated wiping does not corrupt adjacent allocations |

### Fragmentation acceptance criteria

- Zero-size objects are handled consistently.
- Fragment size cannot silently become zero.
- Total size is not overallocated or truncated.
- Remainder fragments are shorter than the configured fragment size.
- Freeing an object releases every fragment and no more.

---

## Phase 3 — Test and Continuous-Integration Foundation

**Priority:** P1  
**Exit criterion:** Automated tests exercise public behavior and run across the supported toolchains.

| Work item | Deliverable | Exit criteria |
|---|---|---|
| Expand CUnit tests | CRUD, realloc, fragmentation, wiping, and failure tests | Every public API has positive and negative cases |
| Add sanitizer jobs | AddressSanitizer and UndefinedBehaviorSanitizer coverage | Unsafe lifecycle behavior fails CI |
| Repair CI matrix | Correct Linux and Windows setup | Supported compiler jobs configure and pass |
| Include `dev` in CI | Automated validation of active development | Push and PR events run tests on `dev` |
| Build on clean environments | Repeatable dependency installation | CI does not depend on pre-existing workspace artifacts |
| Produce test reports | Machine-readable and readable CTest output | CI provides actionable failures |

---

## Phase 4 — Security-Scheme Program

**Priority:** P1/P2  
**Exit criterion:** Implemented schemes match their threat-model claims and have dedicated tests.

| Scheme | Current status | Roadmap action |
|---|---|---|
| Sensitivity classification | Partial | Validate grade-to-scheme mapping and reject unknown grades |
| Fragmentation | Partial | Complete and test before exposing as an alpha guarantee |
| Data wiping | Partial | Complete lifecycle integration and validate overwrite behavior |
| Encryption | Placeholder | Add an algorithm, key lifecycle, and threat-model specification |
| Noising | Placeholder | Specify a side-channel model and measurable mitigation |
| Hashing | Placeholder | Integrate only with a defined integrity or verification purpose |
| Secure key storage | Placeholder | Implement key isolation and lifecycle only after cryptographic design review |

No security scheme should be considered complete until all of the following exist:

- A written threat model.
- Documented trust boundaries.
- Deterministic configuration.
- Positive and negative tests.
- Explicit non-guarantees and residual risks.
- An independent implementation review.

---

## Phase 5 — Alpha

**Priority:** P1  
**Exit criterion:** A documented, stable, limited API that is consistently tested across supported platforms.

### Alpha requirements

- `sfp_malloc`, `sfp_calloc`, `sfp_realloc`, and `sfp_free` are implemented.
- Invalid handles have documented behavior.
- Fragmentation and wiping have stable implementations.
- Linux and Windows builds pass.
- Public documentation distinguishes implemented features from planned features.
- Known limitations are documented at the API and threat-model level.
- A release checklist and migration policy exist.

### Alpha scope exclusions

The following should not be included in the alpha claim unless independently verified:

- Full memory encryption.
- Side-channel resistance.
- Secure key storage.
- Guaranteed deletion from all storage media.
- Thread safety.
- Cryptographic hardening.
- Protection against a debugger or host-process compromise.

---

## Phase 6 — Beta and Hardening

**Priority:** P1/P2  
**Exit criterion:** The API passes extended testing, portability validation, and security review.

| Work item | Deliverable |
|---|---|
| Thread-safety policy | Either guarantee synchronization or document that objects are not thread-safe |
| Cross-platform API review | Consistent behavior for supported C and platform combinations |
| Documentation and examples | Public usage examples for all supported APIs |
| ABI and API policy | Stability and deprecation rules |
| Fuzz and stress testing | Random lifecycle sequences and large/zero-size allocations |
| Static analysis | Compiler warnings, analyzers, and reproducible findings |
| Security review | Threat model, implementation review, and remediation tracking |
| Packaging | Installable CMake package or another documented distribution method |

---

## Phase 7 — 1.0

**Priority:** P2  
**Exit criterion:** Supported API, reviewed implementation, reproducible builds, and maintained releases.

1. Publish a stable public API.
2. Remove or clearly isolate experimental interfaces.
3. Complete all cryptographic and security documentation.
4. Add release artifacts and signed or traceable provenance where feasible.
5. Publish a supported-platform matrix.
6. Document maintenance, issue triage, vulnerability reporting, and support windows.
7. Obtain an independent security assessment and publish a summary of findings and mitigations.

---

## 90-Day Execution Plan

| Window | Primary objective | Success gate |
|---|---|---|
| Days 1–30 | Repair build and headers | Fresh build and test configuration succeeds |
| Days 31–60 | Rewrite object lifecycle and public allocation behavior | Sanitizer-backed CRUD and realloc tests pass |
| Days 61–75 | Stabilize fragmentation and wiping | Fragmented round-trip and free lifecycle tests pass |
| Days 76–90 | Expand CI and document limitations | `dev` CI passes with a small but meaningful test matrix |

## Definition of Done

A roadmap item is complete only when it has:

- Implementation changes in scope.
- Focused tests that fail without the change.
- Updated public documentation.
- A clean build.
- Passing targeted tests.
- AddressSanitizer validation where memory lifetime is changed.
- An explicit entry describing any unresolved limitation.
