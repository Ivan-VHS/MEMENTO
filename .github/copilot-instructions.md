# MEMENTO repository instructions

Read `AGENTS.md` first, then the RIFT schema, native C ABI, lifecycle contract and relevant test workflow. Apply the path-specific requirements in `.github/instructions/language-harness.instructions.md`.

## Product and ownership

- MEMENTO is a local-first task, memo and alert contract system. Its durable value is explicit typed state, revision history, deterministic projections and safe recovery.
- C11 owns the native RIFT validation and lifecycle contract. Swift/desktop and Python/reference surfaces must use that contract rather than redefining it.
- Reaper may own shared policy/query behavior, but cannot silently change RIFT wire semantics.
- Do not claim cloud sync, distributed consistency or production desktop guarantees unless implemented and verified.
- Keep data local by default. No hidden telemetry, uploads or remote inference over private records.

## Agent workflow

- Preserve field IDs, envelope layouts, version rules, error codes and API compatibility.
- Test malformed/truncated envelopes, maximum lengths, duplicate identifiers, illegal transitions, stale revisions and interrupted persistence.
- Run native CMake/CTest and the relevant Swift/Python checks for touched surfaces.
- Treat host UI tests separately from native contract tests.
- Report exact evidence and known gaps. Do not treat a passing smoke test as a full production qualification.
