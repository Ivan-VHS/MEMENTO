#include "memento/rift.h"

#include <string.h>

static int transition_allowed(rift_status current, rift_status target)
{
    if (current == RIFT_STATUS_CRYSTALLIZED) return 0;
    if (current == RIFT_STATUS_ACTIVE &&
        (target == RIFT_STATUS_ARCHIVED ||
         target == RIFT_STATUS_CRYSTALLIZED)) return 1;
    if (current == RIFT_STATUS_ARCHIVED &&
        (target == RIFT_STATUS_ACTIVE ||
         target == RIFT_STATUS_CRYSTALLIZED)) return 1;
    return 0;
}

rift_result rift_workspace_transition(rift_workspace *workspace,
                                      const char *sticker_id,
                                      rift_status target,
                                      uint64_t event_time_ms)
{
    size_t index;
    if (workspace == NULL || sticker_id == NULL ||
        target < RIFT_STATUS_ACTIVE || target > RIFT_STATUS_CRYSTALLIZED) {
        return RIFT_INVALID_ARGUMENT;
    }
    for (index = 0u; index < workspace->count; ++index) {
        rift_sticker *sticker = &workspace->stickers[index];
        if (strcmp(sticker->id, sticker_id) != 0) continue;
        if (!transition_allowed((rift_status)sticker->status, target)) {
            return RIFT_INVALID_TRANSITION;
        }
        if (event_time_ms < sticker->updated_ms) return RIFT_INVALID_ARGUMENT;
        sticker->status = (uint8_t)target;
        sticker->updated_ms = event_time_ms;
        ++workspace->revision;
        return RIFT_OK;
    }
    return RIFT_NOT_FOUND;
}

