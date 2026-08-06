# mathbin

![CI](https://github.com/ehrlz/mathbin/actions/workflows/build-tests.yml/badge.svg)
![85% coverage](https://github.com/ehrlz/mathbin/actions/workflows/coverage.yml/badge.svg)

A header-only C++20 library of numerical methods built as a personal long-term reference implementation.

## Design principles

- Header-only, `INTERFACE` only CMake target — drop it in with `add_subdirectory` or `FetchContent`
- C++20
- Every method returns a structured result
- No third-party runtime dependencies. Catch2 is test-only.

## Scope
- **Root-finding**: Newton-Raphson
- `<Expanding>`

## Building

Configure:
```bash
cmake --preset debug    # debug
cmake --preset release  # optimized
cmake --preset asan     # sanitizers
cmake --preset coverage # coverage
```

Build:
```bash
cmake --build --preset debug
cmake --build --preset release
cmake --build --preset asan
cmake --build --preset coverage
```

## Testing

[Catch2](https://github.com/catchorg/Catch2) is used for testing:

```
ctest --preset debug
ctest --preset release
ctest --preset asan
ctest --preset coverage
```

## CI

Each commit in `main`:
- Compiles in `gcc`
- Compiles in `clang`
- Compiles in `cl` (Windows)
- The whole project has a **85% coverage**

