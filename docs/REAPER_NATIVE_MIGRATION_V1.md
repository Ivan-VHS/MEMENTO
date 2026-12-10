# Reaper-native migration contract

**Status:** planning contract; Python cutover is not complete.  
**Target:** native C11 RIFT APIs and the existing Qt desktop remain the data and UI foundation. Reaper may own portable workflow validation and contract orchestration without replacing native persistence.

## What must move

Inventory Python scripts, data validators, fixture generators, packaging, release workflows and any Python runtime path. Migrate behavior while preserving RIFT schemas and local-first persistence semantics. Do not put a managed runtime in the native C11 persistence API or Qt event loop.

## Target architecture

- C11 owns RIFT record validation, lifecycle transitions, bounded state, revision checks, Capsule snapshot interfaces and local persistence APIs.
- Reaper owns portable declarative workflow rules, schema cross-checks and deterministic policy orchestration when shared across repositories.
- Qt/C++ owns the native desktop UI.
- SQLite transactions, optimistic concurrency, append-only evidence and recovery behavior remain stable.
- Native test tools consume versioned JSON fixtures; no Python interpreter is needed to create or validate them.

## Required migration gates

1. Freeze fixtures for task/memo/alert creation, updates, revision conflicts, due projections, lifecycle transitions, import/export, snapshot verification and corruption recovery.
2. Move each Python-only validator or generator to Reaper or native C11/C++ with explicit ownership and tests.
3. Keep database transaction boundaries and failure states identical; compare stored JSON and database records across old/new paths.
4. Verify native CLI/workbench behavior without Python, including recovery and read-only inspection paths.
5. Remove package metadata, setup-python actions and Python release dependencies only after a Python-absent native CI job succeeds.

## Definition of done

A clean environment with C11/C++ and the declared native desktop dependencies can build, test, persist, export, recover and package MEMENTO without installing or invoking Python.
