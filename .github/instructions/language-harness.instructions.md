---
applyTo: "**/*.c,**/*.h,**/*.cpp,**/*.py,**/*.rpr,**/*.swift,**/*.sh,**/*.s,**/*.asm,**/*.js,**/*.html,**/*.css"
---

# MEMENTO — language-aware contract harness

Read `AGENTS.md`, `.github/copilot-instructions.md`, the RIFT envelope schema, native C ABI and lifecycle contracts before editing.

## Language ownership and rules

- **C11 (`.c`, `.h`)** owns the native RIFT validator and lifecycle primitives. Preserve envelope layout, version tags, field bounds, ownership, error codes and ABI. Check all length arithmetic and reject malformed/truncated data.
- **C++ (`.cpp`)** is limited to documented desktop/UI integration. Keep persistence and lifecycle decisions in the native RIFT contract.
- **Reaper (`.rpr`)** expresses shared application/query policy; it does not override versioned RIFT wire semantics.
- **Python (`.py`)** supports reference tools and validation. Do not present Python-only success as proof that the native library or desktop adapter behaves identically.
- **Swift (`.swift`)** owns the documented client adapter; preserve C/Swift ownership and error translation, including failed allocation and teardown.
- **Assembly (`.s`, `.asm`)** belongs only at a versioned native bridge boundary. Document stack/register clobbers and test against the C reference.
- **Shell (`.sh`)** is reproducible build glue; avoid destructive filesystem/database operations by default.
- **JavaScript/HTML/CSS** are view/integration surfaces. Render escaped user content and never bypass lifecycle validation from the UI.

## Eval-driven lifecycle tests

- Cover create/read/update/transition/delete where supported, stale versions, duplicate IDs, missing data, maximum lengths, invalid transitions and crash/restart recovery.
- Test replay determinism and persistence failure handling.
- Run CMake/CTest and Swift package tests for native bridge changes; run focused Python tests for host adapters.
- Never claim cloud sync, production desktop status or distributed consistency unless those paths are implemented and verified.