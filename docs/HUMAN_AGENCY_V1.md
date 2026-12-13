# Human Agency — MEMENTO RIFT Adapter

MEMENTO's existing RIFT history, Capsule snapshots and stale-safe recovery remain canonical. The native C11 extension in `native/rift/` fills collaboration, attention, privacy and context contracts.

## Implemented

- Deterministic collaboration register merge with author and logical clock.
- Inspectable privacy receipts and subject-level erasure.
- Scoped context with explicit subject, consumer and expiry.
- Human-confirmed proposals for irreversible agent operations.
- Adaptive access profile and attention budget.
- Evidence factor ordering and read-only, capability-limited extension actions.

## Verify

```sh
cmake -S native/rift -B build/rift -DBUILD_TESTING=ON
cmake --build build/rift --parallel
ctest --test-dir build/rift --output-on-failure
```

## Boundaries

The extension does not replace RIFT state persistence or Capsule recovery. In-memory erasure must be paired with deletion in the host's durable stores. It does not implement distributed sync or a notification daemon.
