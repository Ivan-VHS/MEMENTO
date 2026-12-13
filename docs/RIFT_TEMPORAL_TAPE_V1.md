# RIFT Temporal Tape v1 — event notation proposal

**Owner:** MEMENTO  
**Extension:** `.riftlog`  
**Domain:** local-first task, memo and alert state  
**Status:** notation proposal only. Existing RIFT schemas and Reaper reference examples remain authoritative; no new parser is implemented here.

## 1. Semantic identity

RIFT is a temporal record system, not a scripting language. Its source notation is an append-only tape of four record kinds:

- `+` creates a versioned sticker;
- `~` records a legal lifecycle transition;
- `?` requests a deterministic projection using an injected clock;
- `^` checkpoints a complete workspace snapshot.

The tape does not execute arbitrary actions. It compiles to validated domain events and pure projections over the MEMENTO state model.

## 2. Example

~~~riftlog
RIFT-TAPE / 1
WORKSPACE "week-close"
CLOCK FROM HOST "2026-12-13T08:00:00Z"

+ "tax-review" TASK
  TITLE "Review the tax documents"
  PRIORITY 6
  DUE "2026-12-15T12:00:00Z"
  TAG "finance"
  TAG "review"

+ "studio-note" MEMO
  TITLE "Keep the sample source list"
  BODY "Preserve source and rights notes with every print"

~ "tax-review" ACTIVE => ARCHIVED AT CLOCK

? DUE WITHIN 48h FROM CLOCK AS "upcoming"

^ CAPSULE "week-close" KEEP 32
~~~

This syntax is a proposal, not a replacement for the current Reaper `.rpr` reference examples or the JSON state schemas.

## 3. Grammar sketch

~~~ebnf
tape        = header, workspace, clock, { create | transition | projection | checkpoint } ;
header      = "RIFT-TAPE", "/", "1" ;
workspace   = "WORKSPACE", string ;
clock       = "CLOCK", "FROM", "HOST", string ;
create      = "+", string, sticker_kind, field_block ;
transition  = "~", string, status, "=>", status, "AT", "CLOCK" ;
projection  = "?", projection_kind, "WITHIN", duration, "FROM", "CLOCK", "AS", string ;
checkpoint  = "^", "CAPSULE", string, "KEEP", integer ;
~~~

The final grammar must specify field ordering, duplicate-field rejection, escaping, timestamp format, duration syntax and source spans.

## 4. Temporal semantics

- CLOCK is supplied by the host and must be a finite, non-negative epoch value or an explicitly normalized timestamp. The tape never reads the wall clock.
- Every create record receives a stable ID and an initial revision. Replacement increments the revision exactly once.
- A transition must match the current status and one of the allowed lifecycle edges: active to archived, archived to active, active to crystallized, or archived to crystallized.
- Crystallized is terminal in normal lifecycle operations. Recovery is a separate full-snapshot operation.
- Projection records are pure. They cannot send notifications, poll devices, access networks or mutate stickers.
- Checkpoints preserve complete state and are bounded. Undo/redo must compare complete before/after snapshots and reject stale restoration.
- Replaying the same tape with the same initial state and supplied clock yields the same event and projection sequence.

## 5. Type and effect boundary

The source vocabulary is intentionally finite: task, memo and alert; bounded text; priority; timestamps; tags; trigger descriptors; position; and lifecycle state. There are no user-defined functions, loops, arbitrary callbacks, ambient timers, background workers or dynamic imports.

The only effects are local validated state construction and caller-requested snapshot persistence. A future platform host may separately request notification delivery, but the tape cannot authorize it.

## 6. Distinctiveness rules

RIFT is an event-time notation for a bounded workspace state machine. It does not use the evidence-admission model of OPQ, the numeric DAG of PFL, the musical bar grid of VSN or the mathematical derivation records of K3-Lab.

## 7. Implementation gate

An executable frontend must compile to the existing RIFT domain API, not duplicate its lifecycle logic. Tests must cover duplicate IDs, invalid fields, stale clocks, illegal transitions, terminal crystallization, outbox bounds, complete snapshot recovery and deterministic replay. Until then, `.riftlog` remains design-only.
