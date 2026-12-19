# MEMENTO documentation

## Shared ecosystem architecture

- [Ivan-VHS ecosystem architecture v1](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_ECOSYSTEM_ARCHITECTURE_V1.md) — shared ownership, module boundaries, versioned contracts, compatibility and CI rules across the eight repositories.

## Start here

- [Project overview](../README.md) — product scope, requirements, current desktop boundary and build entry points.
- [RIFT v2 architecture](RIFT_V2.md) — current workspace, record, lifecycle, persistence and recovery model.
- [RIFT v1 contract](RIFT_V1.md) — original versioned RIFT record contract.

- [Documentation control](DOCUMENTATION_CONTROL.md) — MEMENTO-specific rules for RIFT schemas, time units, state revisions and lifecycle semantics.

## RIFT and application contracts

- [Function-access audit](FUNCTION_ACCESS_AUDIT_V1.md) — bounded native function-access contract and audit scope.
- [MORA integration](../integrations/mora/README.md) — host-surface adapter contract; not proof of an activated MORA desktop shell.

## Native and platform work

- [Native polyglot toolchain](NATIVE_POLYGLOT_TOOLCHAIN_V1.md) — cross-language toolchain boundaries and maturity.
- [Native language support](NATIVE_LANGUAGE_SUPPORT_V1.md) — supported native-language and backend contract.
- [Mobile platform profile](MOBILE_PLATFORM_PROFILE_V1.md) — mobile platform assumptions and integration boundaries.
- [Native-language support workstream](engineering/next10/native-language-support-v1.md) — staged implementation plan.

## Architecture and governance

- [Realization system](REALIZATION_SYSTEM_V1.md) — distinction between requirements, implementation and verification evidence.
- [Editorial shell UX standard](EDITORIAL_SHELL_UX_STANDARD_V1.md) — interface and documentation presentation rules.
- [Eight-repository mesh](IVAN_VHS_EIGHT_REPOSITORY_MESH_V1.md) — cross-repository ownership and integration map.

## Documentation maintenance

- [Ivan-VHS unified documentation standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/UNIFIED_DOCUMENTATION_STANDARD.md) — shared maturity, evidence, localization and lossless-compaction rules.

- [Documentation compression and integrity standard](DOCUMENTATION_COMPRESSION_STANDARD.md) — remove repetition without losing contracts, limits, diagnostics, recovery or evidence.

**Evidence rule:** a schema or design is not a running feature. Keep the Reaper reference-runtime and native C11 implementation scopes separate; describe MORA and other host adapters as specified until executable integration is verified.

## Repository structure

- [Repository structure profile](REPOSITORY_STRUCTURE_PROFILE.md) — canonical directory map, ownership boundaries and safe migration rules.
- [Unified repository structure standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/REPOSITORY_STRUCTURE_STANDARD.md) — shared rules for files, branches, history and CI.

## Repository reorganization

- [Repository-specific reorganization plan](REPOSITORY_REORGANIZATION_PLAN.md) — concrete migration priorities, canonical paths, safety boundaries and acceptance checks.
