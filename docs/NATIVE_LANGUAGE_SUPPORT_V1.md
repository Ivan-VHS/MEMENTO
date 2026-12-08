# MEMENTO — Embedded C / Assembly / Swift bridge v1

## Purpose

MEMENTO/RIFT retains Reaper as the canonical domain validator and persistence contract owner. The C11 bridge checks only a bounded sticker envelope using existing limits (ID 128, title 512, body 16384, type/status 0–2, priority 0–10); it does not mutate state, history, undo or the outbox. Swift is a client-side typed adapter. Assembly is only a bounded byte-search leaf; Capsule durability remains the Reaper runtime responsibility.

## Build and verify

```sh
cmake -S native/embedded -B build/native-embedded
cmake --build build/native-embedded --parallel
ctest --test-dir build/native-embedded --output-on-failure
cmake -S native/embedded -B build/native-embedded-c -DREPO_ENABLE_X86_64_ASM=OFF
cmake --build build/native-embedded-c --parallel
ctest --test-dir build/native-embedded-c --output-on-failure
swift test --package-path native/embedded
```

The C API checks the caller-provided byte spans before any state operation. It preserves the RIFT domain's current type/status and priority ranges. The assembly implementation is optional on Linux x86-64; SwiftPM uses the portable C path.

## Support boundary

No new persistence format, notification scheduler, network transport, hidden clock, polling loop, delivery side effect or background process is introduced. The bridge does not implement sticker lifecycle transitions, revision changes, history, undo/redo, outbox semantics or Capsule recovery; those remain canonical Reaper contracts.
