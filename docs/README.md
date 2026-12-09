# MEMENTO documentation

MEMENTO documents typed task, memo and alert records, RIFT lifecycle/state contracts, native C11 adapters and host-workbench integration. The project README is the entry point for build and verification commands; this index maps the detailed contracts.

## Start here

- [Project overview and quick start](../README.md) — product scope, schemas, lifecycle, deterministic projection and build/test commands.
- [RIFT v2](RIFT_V2.md) — current workspace-state model, validation, history, persistence and recovery boundaries.
- [RIFT v1](RIFT_V1.md) — original record contract and compatibility context.
- [Editorial shell UX standard](EDITORIAL_SHELL_UX_STANDARD_V1.md) — workbench information architecture and interaction requirements.
- [Function access audit](FUNCTION_ACCESS_AUDIT_V1.md) — native capability inventory and evidence boundaries.

## Architecture and integration

- [Realization system v1](REALIZATION_SYSTEM_V1.md) — project architecture and staged implementation responsibilities.
- [Eight-repository mesh](IVAN_VHS_EIGHT_REPOSITORY_MESH_V1.md) — cross-project ownership and integration map.
- [Native language support](NATIVE_LANGUAGE_SUPPORT_V1.md) — Reaper/Pytyliki ownership and migration constraints.
- [Native polyglot toolchain](NATIVE_POLYGLOT_TOOLCHAIN_V1.md) — native toolchain boundaries and qualification gates.
- [MORA integration](../integrations/mora/README.md) — specified host-panel adapter; not a running desktop shell.
- [Native function access](../native/function_access/README.md) — C API and build/test scope.
- [Native subsystem overview](../native/README.md) — native source and library layout.
- [Native language examples](../examples/native-languages/README.md) — illustrative examples and their implementation limits.

## Platform and maintenance

- [Mobile platform profile](MOBILE_PLATFORM_PROFILE_V1.md) — mobile host constraints and capability boundaries.
- [Next-10 native language support plan](engineering/next10/native-language-support-v1.md) — staged migration work and acceptance gates.
- [Repository-wide documentation and semantics standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md) — maturity vocabulary, evidence, semantic compaction and publication rules.

## Reading and evidence rules

Treat schemas as data-shape contracts, not proof of runtime behavior. Distinguish the Reaper reference runtime from native C11 libraries and the Qt host application. Do not infer network synchronization, background notifications, kernel integration or full value-model parity from a specification or passing subset test. Record the exact revision and checks behind implementation claims.
