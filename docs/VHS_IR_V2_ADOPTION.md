# VHS-IR v2 adoption — MEMENTO

**Role:** RIFT language workflows, persistence, query execution and application state.  
**Current status:** RIFT source and native integration surfaces exist; verified VHS-IR execution is not yet claimed.

## Canonical contract

All executable cross-language modules target **VHS-IR v2**. Reaper owns its semantic contract; the machine schema is [v2 IR schema](https://github.com/Ivan-VHS/Reaper/blob/main/language-fabric/v2/ir.schema.json), and the normative design is [VHS-IR v2 — Unified Executable IR](https://github.com/Ivan-VHS/Reaper/blob/main/docs/VHS_IR_V2_UNIFIED_EXECUTION.md). The shared opcode and repository/language registries are maintained in the Reaper repository under `language-fabric/v2/`.

A repository adapter must preserve the source language's observable behavior, source-byte spans, type identity, evaluation order, errors, ownership/lifetime, effects, ABI and resource limits. An adapter is not complete because a parser accepts a file or because a source-language name appears in a manifest.

## Required adapter lifecycle

1. Identify the exact language, version, dialect, compiler/toolchain and source digest.
2. Parse using the language's authoritative frontend and retain UTF-8 byte source maps.
3. Build a typed semantic model; preserve the source language's runtime profile.
4. Lower only supported constructs into registered VHS-IR v2 operations.
5. Run structural, CFG/dominance, type, effects, ownership, exception, concurrency and target-ABI verification.
6. Execute through a qualified VHS VM or backend and compare against the authoritative language runtime.
7. Publish conformance evidence and the exact implemented feature matrix.

Unverified constructs must fail closed or stay outside the executable module. They must not be silently replaced with a similar-looking operation.

## Existing implementation anchors

- `rift/` — RIFT source modules for domain, interaction, notifications, persistence, query and policy.
- `native/` — C/C++ native integration boundary.
- `apps/`, `tests/` and `tools/` — application and verification surfaces.

## MEMENTO responsibilities

- Preserve RIFT's source identity and language semantics in a dedicated frontend adapter.
- Lower executable domain and interaction logic to common typed CFG/SSA.
- Represent persistence and query access through explicit typed resources, parameterized SQL operations, transaction scopes and database effects.
- Preserve transaction isolation and commit/rollback behavior; never flatten transactional operations into untracked string execution.
- Keep notifications, filesystem changes and network calls as explicit effects with capability grants.
- Treat stored records and user content as data; loading a record is not equivalent to executing it.

## Acceptance gates

Require query-plan/type checks, parameter binding tests, transaction rollback and cleanup tests, concurrency/ordering fixtures, source-map correctness, capability-denial tests and differential RIFT behavior tests. Unsupported operations must remain outside the executable module until a backend can prove them.
