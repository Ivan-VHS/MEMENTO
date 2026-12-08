# MEMENTO repository engineering agreement

MEMENTO is a local-first attention workspace. RIFT is its first functional slice and owns the typed sticker contract, lifecycle, deterministic notification projections, Capsule persistence, Undo behavior, local outbox model and MORA layout policy.

## Domain rules

- Keep notification projections pure and derive them from explicit inputs, including `now_ms`. Do not add hidden wall-clock reads, background polling or implicit push side effects.
- Keep domain state separate from UI visibility and transient presentation state.
- Preserve complete before/after snapshots and relevant relationships for every operation advertised as undoable.
- Keep persistence local-first. A local outbox model is not peer discovery, transport, mesh handshake or successful remote delivery.
- Preserve the current Reaper syntax/runtime boundary. A partial native compiler path is an eligibility probe, not a production guarantee.

## State, persistence and recovery

- Define valid lifecycle transitions, error results and idempotency behavior for every sticker mutation.
- Capsule save/restore must define versioning, ownership, failure atomicity and behavior for malformed or interrupted state.
- Test save/restore equivalence, recovery after interruption, stale or duplicate outbox deltas, cancellation and retry behavior.
- Keep responsive layout changes from mutating domain state; honor keyboard, pointer, touch and accessibility behavior without hidden state loss.

## Engineering and verification

- Add positive, negative, malformed-input, boundary and deterministic replay tests for changed contracts.
- Preserve serialized data and IDs; use versioned migration and compatibility fixtures for format changes.
- State exactly which runtime, storage adapter and transport pieces are implemented, partial or planned.
- Keep changes focused and reviewable; no generic framework or hardware/OS feature is added without an owned product requirement.

## AutoForge ecosystem hardening

Use the [VHS AutoForge Ecosystem Hardening Standard](https://github.com/Ivan-VHS/Reaper/blob/main/docs/AUTOFORGE_ECOSYSTEM_HARDENING_V1.md) as the cross-repository adoption map. Apply the MEMENTO section only. Treat its criteria as acceptance gates, not feature claims.


## Ivan=VHS portfolio identity (mandatory)

Use **Ivan=VHS** as the exact visible parent-brand wordmark on first-party repository surfaces. Keep the GitHub owner slug **Ivan-VHS** unchanged in URLs, clone paths, package coordinates and technical identifiers. Use this repository's `assets/ivan-vhs-brand.svg` as the parent lockup and keep the product's own wordmark, palette and task-specific visual grammar intact. Do not replace a product identity with a generic parent logo.

Do not add third-party company logos, promotional attribution banners or assistant-specific identity strings to first-party UI, screenshots, READMEs or product documentation. Provider interoperability, wire-format, SDK, dependency, model and service references may remain only where technically necessary and must be described neutrally and accurately. Preserve all licences, copyrights, upstream notices, vendor dependency attribution and provenance records. Never falsify provider compatibility or imply endorsement.

For visual changes, read the central [Ivan=VHS Portfolio Brand Standard v1](https://github.com/Ivan-VHS/Reaper/blob/brand/ivan-vhs-identity-2026-12-08/docs/IVAN_VHS_BRAND_STANDARD_V1.md), verify local asset references, and retain product-specific design tokens. The README must show the local parent lockup near the project heading and link to the standard.
