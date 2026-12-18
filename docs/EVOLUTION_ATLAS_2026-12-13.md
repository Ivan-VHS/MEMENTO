# MEMENTO — RIFT Capsule Reliability Atlas 2026

> **Status:** design/content proposal dated 2026-12-13. This document does not claim the proposed capabilities are already implemented or released.

![MEMENTO — RIFT Capsule Reliability Atlas 2026](EVOLUTION_ATLAS_2026-12-13.svg)

## Purpose and decision

MEMENTO remains a local-first RIFT engine for tasks, memos and alerts. The reliability opportunity is to make time, notification delivery and backup recovery first-class contracts while ensuring UI state never becomes a second source of truth.

**Design thesis:** Keep the record canonical; treat timelines, reminders and notifications as derived views.

## Proposed capability package

### 1. RIFT Schema and Migration Ledger

Keep record schema versions separate from workspace-state versions. Validate unknown fields, preserve safe extensions and reject unsupported future versions clearly. Make migrations transactional and restartable.

**Acceptance direction:** A failed migration leaves the prior workspace usable and records the exact failure stage.

### 2. Time and Due Projection

Require explicit timestamp semantics and timezone context for local calendar schedules. Test repeated/skipped wall-clock times at daylight-saving transitions, timezone changes and clock adjustments.

**Acceptance direction:** Due projection is derived from canonical time fields; opening a screen never rewrites the record.

### 3. Nudge Delivery Receipts

Treat notification delivery as an output, not a lifecycle transition. Add idempotency keys, retry limits, suppression policy, quiet-window handling and delivery/error receipts.

**Acceptance direction:** A failed OS notification must not mark a task completed, dismissed or otherwise changed.

### 4. Capsule Backup and Restore

Create consistent snapshots with workspace version, file hashes, record counts and a recovery manifest. Restore into a temporary workspace, validate it fully, then switch atomically.

**Acceptance direction:** Never overwrite the only good copy before a candidate restore is verified.

### 5. Timeline, Threads and Workbench

Build sorted timeline views and thread links from canonical records. Provide quick capture, filters, keyboard navigation and clear empty/error states. Links reference stable IDs rather than copying record bodies.

**Acceptance direction:** Desktop and CLI use the same native RIFT validation/persistence boundary.

## Versioned contracts to define

- `memento.rift.sticker.v1` remains canonical; incompatible changes receive a new version.
- `memento.rift.state.vN` describes workspace metadata and is versioned independently.
- `rift.migration-receipt.v1` captures source/target versions, counts, warnings, digest and outcome.
- `rift.nudge-receipt.v1` records due projection, channel, attempt, idempotency key and delivery status.
- `rift.capsule-manifest.v1` lists snapshots, hashes, schema versions and restore compatibility.

## Verification and quality gates

1. Property tests for record bounds, IDs, monotonic revisions and lifecycle transitions.
2. Timezone/DST tests for missing/repeated local times and timezone changes.
3. Notification retry tests proving idempotency and no mutation of canonical record state.
4. Crash-injection tests at each stage of atomic migration and restore.
5. Corrupted-backup tests for missing files, hash mismatch and incompatible schema.
6. UI/API parity tests proving the same state is shown by every adapter.
7. Accessibility/keyboard-flow tests for capture, triage, edit and restore.

## Non-negotiable boundaries

- MEMENTO owns tasks, memos, alerts and personal/work context lifecycle.
- Ynifed owns formal decision rationale and evidence records.
- SAM owns GitHub state; MEMENTO stores explicit follow-up references only.

**Cross-repository ownership:** Ynifed owns formal decisions; SAM owns repository/PR state; Duck owns native OS notification services when they exist. MEMENTO provides local records and user-visible adapters.

## Visual and product surfaces

The companion SVG is an architectural map for documentation, release notes and review discussion. It is deliberately labeled as a proposal. Before publishing product screenshots or feature claims, replace conceptual elements with captures from a verified build. Keep diagrams accessible, version-controlled and consistent with source contracts.

Recommended follow-on visual set:
- component map showing ownership and data flow;
- state-machine view for the primary lifecycle;
- diagnostic/evidence example with realistic values;
- storyboard for the main desktop/CLI workflow;
- verification map showing which claims are actually covered.

## Delivery sequence

1. Harden schema versioning and atomic migrations.
2. Ship timezone-aware projections and idempotent Nudge receipts.
3. Add verified backup/restore and the Workbench recovery flow.

## Release readiness checklist

- [ ] Each proposed feature has an owner and bounded acceptance criterion.
- [ ] Existing canonical contracts and project terminology are reused where possible.
- [ ] No unsupported capability is described as shipped, stable or production-ready.
- [ ] Negative tests cover missing, stale, malformed and ambiguous inputs.
- [ ] The diagram matches the implementation boundary and has accessible text.
- [ ] CI, independent review, rights/licensing and release evidence are checked before public release.
- [ ] The default branch remains unchanged until review and required checks pass.

## Change policy

This atlas is additive. It does not silently replace existing architecture, licenses, API contracts, release workflows or safety policy. If an existing normative document conflicts with a proposal here, resolve the conflict explicitly and update the canonical source first.

---
*Prepared for the MEMENTO repository by the Ivan-VHS ecosystem content pass.*
