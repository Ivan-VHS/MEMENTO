# Native language conformance kit

This directory is a buildable interoperability fixture for the repository's
native-language layer. It keeps the code small enough to review while exercising
real compilation, linking, boundary checks and C ABI calls.

## Embedded C

The C target is freestanding-compatible and uses fixed-width integer types.
The checked arithmetic API exposes signed 32-bit addition, subtraction and
multiplication. All three operations reject a null output pointer and signed
overflow without modifying the caller's output value on failure. The Swift
wrapper presents the same operations as optional-returning typed functions.

The x86-64 GNU AS and NASM fixtures implement signed 64-bit add/subtract/multiply
for in-range operands using the System V AMD64 calling convention. They are
exercised through the same C ABI header and tests.

```sh
cmake -S examples/native-languages -B build/native-languages -DIVHS_C_STANDARD=11
cmake --build build/native-languages --parallel
ctest --test-dir build/native-languages --output-on-failure
```

Use `IVHS_C_STANDARD=17` where the repository's declared C target is C17.

## Assembly

The x86-64 fixtures implement the same C ABI function in GNU AS and NASM
(System V AMD64 calling convention). CMake builds NASM when the assembler is
installed. The ARM fixture is GNU Thumb assembly for Cortex-M4 and is checked
with a freestanding cross-assembler command in CI.

## Swift 6

Swift Package Manager builds the Swift wrapper, executable example and XCTest
suite. The Swift module imports the C target and crosses the language boundary
only through the versioned-by-project C ABI declarations in
`embedded-c/include/ivhs_native.h`.

```sh
swift test --package-path examples/native-languages
swift run --package-path examples/native-languages ivhs-native-demo
```

## Scope

The CI suite verifies the declared compiler targets and ABI examples. It does
not certify every processor, assembler dialect, Swift platform ABI, physical
device, real-time path or foreign-language semantic import. New targets require
their own fixtures and recorded build evidence.
