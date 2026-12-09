# MEMENTO — Mora RIFT workbench integration

**Status:** specified, not activated  
**Surface:** local-first attention workspace panel  
**Contract:** [workbench.v1.json](workbench.v1.json)

Mora is the desktop workspace surface for MEMENTO's RIFT model. It presents typed stickers, status and priority, deterministic reminder projections, exact queries, bounded history, Capsule snapshots, undo/redo and outbox state.

The project already contains the adaptive MORA layout policy in [rift/mora_policy.rpr](../../rift/mora_policy.rpr). This integration contract connects that policy to a future Mora-hosted panel without claiming that a native launcher or complete UI adapter is already implemented.

## Runtime boundary

- The host injects trusted `now_ms` and `capsule_id`; the panel must not read a hidden wall clock.
- Reminder states are derived from explicit time inputs. No polling loop, push transport or network service is introduced.
- Persistence remains local and uses MEMENTO's versioned state and Capsule contracts.
- Undo/redo retains complete snapshots and rejects stale restoration. A toast timeout never expires the recovery record.
- The outbox remains bounded and idempotent; reaching capacity fails closed rather than dropping queued work.
- Unknown or corrupt state is rejected without silent data loss.
- No executable entry point is declared. This is a panel contract, not a native launcher.
- When activated, the panel must render through native Mora host-panel widgets only; browser and WebView implementations are out of scope. The current maturity remains specified, not implemented.

## Responsive workspace

The future native Mora panel consumes the existing MORA layout policy for host-supported desktop, tablet and mobile form factors. Reflow must preserve sticker identity, links, history and outbox state. Theme tokens come from the Mora host through `MORA_THEME_MODE`; the panel does not load remote theme assets or embed a browser.

## Canonical project routes

- [MEMENTO README](../../README.md)
- [RIFT v2 architecture](../../docs/RIFT_V2.md)
- [RIFT v1 contract](../../docs/RIFT_V1.md)
- [Adaptive MORA layout policy](../../rift/mora_policy.rpr)

Any future UI must be a native Mora host-panel surface and retain these data, time, recovery and privacy boundaries. Browser and WebView renderers are not an implementation target.
## Visual reference

The future native panel uses the shared Imperial Noir tonal system: #070707 foundation, #111315 work surfaces, #FFFFFF primary text, #A6A6A6 supporting text and #FFD700 for primary actions/focus. C/G tonic is the stable shell role; Eb/Bb minor-third content is secondary; G/D perfect-fifth actions receive the gold accent. Sticker priority, overdue state and recovery status remain explicit in text and icons. This is a design target, not a claim that the panel has been implemented or validated.

## Mora window profile

See [window-profile.v1.json](window-profile.v1.json). The panel maps the window sample to the RIFT task: a sticker board is primary, while selected-sticker details, complete history, recovery state and outbox receipts remain in the context area. Filters cover tags, status, priority and deterministic upcoming/overdue projections. The host supplies explicit `now_ms`; the panel must not add a hidden clock or polling loop. Mutations stay transactional and undo remains stale-safe. The profile remains **specified, not activated**.
