![Logo](logo.png "Safeheap")

[![build](https://github.com/lumiwyou/safeheap/actions/workflows/build.yml/badge.svg)](https://github.com/lumiwyou/safeheap/actions/workflows/build.yml)
![License](https://img.shields.io/badge/License-GPL--3.0-purple)
![Phase](https://img.shields.io/badge/Phase-Pre--Alpha-blue)

# Safeheap

Safeheap is an experimental C17 library for delegating memory objects to an internal secure-object context. Its goal is to support sensitivity-based memory policies and protections while preserving a standard allocation-style interface.

> [!WARNING]
> Safeheap is in pre-alpha development and is not ready for production or security-sensitive use.

## Public API

Include the umbrella header:

```c
#include <safeheap.h>
```

```c
SecureHandle sfp_malloc(size_t size, Sensitivity grade);
SecureHandle sfp_calloc(int num, size_t size, Sensitivity grade);
SecureHandle sfp_realloc(SecureHandle secure_handle, size_t size);
void sfp_free(SecureHandle secure_handle);
```

Sensitivity grades:

```c
CRITICAL
INTERNAL
PUBLIC
```

## Architecture

![Architecture](docs/Architecture.svg "Safeheap architecture")

The public interface is intended to exchange memory through a `SecureHandle` and User Data Buffer (UDB), backed by a `SecureObjectContext`. The context tracks sensitivity, security-scheme configuration, and memory units.

## Build

Safeheap uses CMake. From the repository root:

```sh
cmake -S . -B build
cmake --build build
```

To run registered tests:

```sh
ctest --test-dir build
```

## Documentation

Generate API documentation with Doxygen:

```sh
doxygen Doxyfile
```

## Project status

The current assessment and implementation risks are maintained in the [December 2026 SITREP](docs/2026/dec/SITREP.md). Future milestones and acceptance criteria are maintained in the [Roadmap](docs/2026/dec/ROADMAP.md).

## License

GPL-3.0-or-later. See [LICENSE](LICENSE).
