# Native Application 2026 — MEMENTO implementation contract

**Product profile:** Local-first task, memo and alert workspace built around RIFT.

> This contract separates verified implementation from roadmap criteria. It is not a claim that all 2026 capabilities are shipped.

## Product boundary

RIFT C11 domain API, Capsule persistence and Qt 6 desktop application.

**Technology surfaces:**
- C11 typed RIFT domain and state transitions
- Local Capsule snapshots and recovery
- Qt 6 host desktop
- Deterministic projections and bounded local outbox

**Current evidence:**
- `README.md`
- `AGENTS.md`
- `native/rift/`
- `apps/desktop/`
- `native/rift/tests/`

**Non-goals:**
- A local outbox is not discovery, transport, mesh handshake or successful remote delivery
- UI visibility must not mutate domain state
- No production cloud sync claim without a transport, conflict policy and recovery tests

## Architecture contract

One-way dependency direction: Domain → Platform adapters → Persistence/IPC → Presentation. Domain transitions and records remain authoritative; the UI is a projection and command surface only.

| Layer | Requirement |
|---|---|
| Domain core | Typed records, pure projections, explicit state transitions and bounded inputs. |
| Platform abstraction | Narrow adapters; OS-specific details do not leak into domain records. |
| Persistence | Local source of truth, versioned schemas, atomic save/restore and explicit recovery. |
| Worker/I/O | Bounded async disk/search/index work; no synchronous I/O on the UI thread. |
| Presentation | Native UI and immutable snapshots; keyboard and accessibility semantics are first-class. |
| Shell | Optional and opt-in; notifications and deep links map to validated domain commands. |

## Implementation maturity

| Capability | Status | Evidence-based note |
|---|---|---|
| native ui | **PARTIAL** | A Qt 6 host desktop uses the native C11 RIFT API; it is not an OS shell or cloud client. |
| local first | **IMPLEMENTED** | Capsule workspace snapshots, local persistence, bounded history and undo are core responsibilities; the outbox is local-only. |
| command palette | **PLANNED** | A keyboard-first action palette is a target, not a shipped feature. |
| shell integration | **PLANNED** | Desktop notifications and deep links must remain opt-in and map to validated RIFT actions. |
| gpu materials | **NOT_APPLICABLE** | Task and memo content must stay readable; glass is limited to non-content navigation chrome. |
| accessibility | **NOT_VERIFIED** | Focus, scaling and live-region behavior need platform-level verification. |

## Visual language and graphics

Semantic tokens: `design-system/native-application-2026.tokens.json`. Project mark: `assets/native-2026/memento-mark.svg`. The tokens extend the existing IVHS Triad 22 palette.

- Use Bento layout only for summaries and navigation; preserve stable reading order and reflow at narrow widths.
- Liquid Glass is limited to non-content navigation and floating controls, with an opaque fallback.
- Records, audit trails, task descriptions and evidence stay on high-contrast opaque surfaces.
- Spring motion is interruptible; Reduced Motion removes spatial movement.
- Icons use self-contained SVG, a 24-unit grid and 1.5-unit strokes.

## Local-first data and task semantics

User data remains locally available. Each mutation has an explicit result, idempotency rule and revision policy. Save/restore is atomic. Undoable changes retain complete before/after snapshots. A local outbox is not a remote transport, peer discovery or delivery receipt.

## Intent and shell interaction

A command palette is a navigation/action surface, never a second business-logic engine. Every command routes to a typed domain operation. Notifications and deep links must be opt-in, validated and deterministic; visibility changes must not mutate domain state.

**Product boundary:** RIFT owns typed domain transitions and complete undo snapshots. Presentation and notification projections must remain deterministic.

## Performance, security and accessibility targets

| Metric | Target | Qualification |
|---|---:|---|
| Cold start to first usable frame | ≤ 250 ms | Target only; pinned hardware required. |
| Idle average CPU | ≤ 0.1% | Event-driven idle over a documented 60-second interval. |
| Search p95 | ≤ 50 ms | Fixed corpus and cold/warm cache result. |
| Frame pacing | Match display refresh up to 240 Hz | Only when renderer and platform support it. |
| Idle memory | Project-specific | No unmeasured figure is claimed. |

Use OS credential stores. Any later network path requires TLS 1.3, strict certificate validation and explicit consent. Primary text must meet WCAG AA 4.5:1, with 7:1 as enhanced target; pointer targets are at least 44 px; text scales to 200%; focus and screen-reader semantics remain available.

## Verification and release acceptance

- CI validates the profile, design tokens, contrast and SVG integrity.
- Test malformed records, duplicate/stale mutations, atomic save/restore, undo and crash recovery.
- Add visual snapshots for themes, high contrast, reduced motion and supported DPI scales.
- Measure startup, idle CPU, memory, search and frame pacing before promoting goals to hard gates.
- Verify that local outbox and archive semantics are not represented as remote synchronization.

**Current state:** the CI contract validates the new architecture and design artifacts only; it does not certify production cloud synchronization, native shell services, performance or accessibility maturity.
