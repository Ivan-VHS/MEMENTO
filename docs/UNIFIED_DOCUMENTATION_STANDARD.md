# Unified Documentation and Semantics Standard

**Canonical specification:** [Ivan-VHS Unified Documentation and Semantics Standard v1.2](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md).

This local page applies the shared documentation policy to MEMENTO's RIFT record and workspace contracts. It does not replace the versioned schemas or lifecycle definitions.

## MEMENTO application

- **Canonical owners:** RIFT sticker/state schemas, workspace architecture, lifecycle transitions, persistence and recovery contracts, native C11 API, reference-runtime examples, tests and user guide.
- **Compression:** preserve schema IDs, field names, types, bounds, timestamp units, revision rules, ordering, capacity limits, failure behavior and recovery semantics.
- **Monolithization:** keep record model, workspace state, lifecycle, persistence/recovery, host UI and integration adapters as complete linked modules with one canonical owner each.
- **Unification:** use the same field and state names in schemas, C API, Reaper reference surface, fixtures, docs and UI. Keep implementation maturity separate from record lifecycle and current runtime state.

MEMENTO remains local-first: do not imply cloud sync, network push, wall-clock polling or notification delivery unless a real, explicit adapter and contract exist. Use [Documentation Control](DOCUMENTATION_CONTROL.md) and [Documentation Compression and Integrity Standard](DOCUMENTATION_COMPRESSION_STANDARD.md) for local review.
