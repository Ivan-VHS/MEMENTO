#include "ivh/function_access.h"

const fa_item fa_project_items[] = {
    {"sticker-domain", "Typed RIFT sticker domain", "Workspace", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "native/rift/src/rift.c · bounded C11 sticker contract", "C implementation covers task/memo/alert core fields, validation and bounded workspace; triggers, links and full schema parity remain outstanding."},
    {"state-validation", "Workspace state and graph validation", "Workspace", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "native/rift/src/rift.c · sticker validation", "C validates bounded sticker fields, tags and timestamps; graph-link validation and full workspace state contract remain outstanding."},
    {"lifecycle", "Archive/restore/crystallize lifecycle", "Workspace", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "rift_workspace_transition", "C supports active↔archived and active/archived→crystallized transitions; persisted history and full-state undo are not yet ported."},
    {"history", "Bounded before/after history", "Workspace", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT state v2", "32-entry domain history is distinct from Capsule snapshots."},
    {"undo-redo", "Full-state Undo/Redo", "Recovery", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT recovery operations", "Stale undo is rejected."},
    {"queries", "Search, tag, type and priority filters", "Navigation", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "rift_workspace_query", "C supports bounded title/body text search, exact tag, type, status and priority filters; host indexing is not implemented."},
    {"notifications", "Deterministic upcoming/overdue feed", "Notifications", FA_STATUS_PARTIAL, FA_ROUTE_C_API, "rift_workspace_notifications", "C computes due feed from caller-supplied now/horizon; delivery adapters, history and host notifications are not ported."},
    {"capsule-store", "Capsule snapshot persistence", "Persistence", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "Reaper Capsule Store", "Current persistence uses reference-runtime backend; native C port is outstanding."},
    {"outbox", "Durable local outbox", "Integration", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT outbox contract", "No BLE/Wi-Fi discovery or remote sync."},
    {"rift-native-c", "MEMENTO RIFT native C11 core", "Workspace", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "native/rift/include/memento/rift.h", "Bounded in-memory sticker lifecycle, validation, queries and time-injected notification projections; no Capsule, undo history, durable outbox or peer transport."},
    {"function-access-c", "Native C function access registry", "Developer tools", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "native/function_access", "Searchable C11 inventory; no RIFT operation is faked."},
};
const size_t fa_project_item_count = sizeof(fa_project_items) / sizeof(fa_project_items[0]);
