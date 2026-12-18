# C-family interoperability profile v1

**Repository:** `Ivan-VHS/MEMENTO`  
**Status:** bounded build-and-test fixtures; MEMENTO's existing archive and application boundaries stay unchanged.

## Supported surfaces

| Language | Pinned surface | Verification |
|---|---|---|
| C | C11 | CMake, boundary, assembly and Swift checks |
| C++ | C++20 | Strict-warning target and `std::optional` wrapper over C ABI |
| C# | C# 12 / .NET 8 | P/Invoke against a dedicated shared C library |
| Objective-C | Clang + Foundation | macOS compile-and-run probe |
| Objective-C++ | Clang++ / C++20 + Foundation | macOS compile-and-run probe |
| Assembly | GNU AS, NASM and Cortex-M4 Thumb | Existing ABI/cross-assembly checks |
| Swift | Swift 6 | Existing SwiftPM/XCTest checks |

## ABI contract

Bridges share only `embedded-c/include/ivhs_native.h`: fixed-width `int32_t`, caller-owned output pointer, null pointer rejection and signed-overflow rejection. The C function retains no pointers and allocates no memory. C++ maps result to `std::optional<int32_t>`; exceptions must not cross the C ABI. C# uses Cdecl plus `UnmanagedType.I1` for native `bool`. Objective-C and Objective-C++ call the same contract in `@autoreleasepool`. The .NET-only shared library `ivhs_native_interop` is separate from the static/Swift targets.

## Build and test

```sh
cmake -S examples/native-languages -B build/native-languages -DCMAKE_BUILD_TYPE=Release -DIVHS_C_STANDARD=11
cmake --build build/native-languages --parallel
ctest --test-dir build/native-languages --output-on-failure
cmake --build build/native-languages --target ivhs_native_shared
LD_LIBRARY_PATH="$PWD/build/native-languages" dotnet run --project examples/native-languages/csharp/NativeInterop.csproj --configuration Release
swift test --package-path examples/native-languages
```

Objective-C and Objective-C++ compile/run in macOS CI. Foreign-language examples remain opt-in interoperability fixtures and do not create a second persistence or archival implementation.

## Not claimed

CUDA, HIP, OpenCL C, C23, GPU execution, Windows x64 assembly and arbitrary compiler/ABI combinations remain unsupported until they have pinned toolchains and repeatable evidence.
