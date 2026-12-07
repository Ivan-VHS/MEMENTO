#include "ivh/function_access.h"

const fa_item fa_project_items[] = {
    {"sticker-domain", "Typed RIFT sticker domain", "Workspace", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "rift/domain.rpr", "Current domain implementation is Reaper reference-runtime source."},
    {"state-validation", "Workspace state and graph validation", "Workspace", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "rift/domain.rpr", "Current contracts validate bounds, identities and graph endpoints."},
    {"lifecycle", "Archive/restore/crystallize lifecycle", "Workspace", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT lifecycle operations", "Crystallized records are terminal except explicit full-state recovery."},
    {"history", "Bounded before/after history", "Workspace", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT state v2", "32-entry domain history is distinct from Capsule snapshots."},
    {"undo-redo", "Full-state Undo/Redo", "Recovery", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT recovery operations", "Stale undo is rejected."},
    {"queries", "Search, tags, type and priority filters", "Navigation", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT query module", "Queries are projections; they do not mutate state."},
    {"notifications", "Deterministic upcoming/overdue feed", "Notifications", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT notifications module", "Host supplies time; domain does not poll or deliver OS notifications."},
    {"capsule-store", "Capsule snapshot persistence", "Persistence", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "Reaper Capsule Store", "Current persistence uses reference-runtime backend; native C port is outstanding."},
    {"outbox", "Durable local outbox", "Integration", FA_STATUS_HOST_ONLY, FA_ROUTE_CLI, "RIFT outbox contract", "No BLE/Wi-Fi discovery or remote sync."},
    {"function-access-c", "Native C function access registry", "Developer tools", FA_STATUS_C_NATIVE, FA_ROUTE_C_API, "native/function_access", "Searchable C11 inventory; no RIFT operation is faked."}
};
const size_t fa_project_item_count = sizeof(fa_project_items) / sizeof(fa_project_items[0]);
