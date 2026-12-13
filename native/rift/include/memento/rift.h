#ifndef MEMENTO_RIFT_H
#define MEMENTO_RIFT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RIFT_MAX_STICKERS 128u
#define RIFT_MAX_TAGS 32u
#define RIFT_ID_CAP 129u
#define RIFT_TITLE_CAP 241u
#define RIFT_BODY_CAP 2049u
#define RIFT_TAG_CAP 65u
#define RIFT_MAX_RESULTS RIFT_MAX_STICKERS
#define RIFT_MAX_FOCUS_RESULTS RIFT_MAX_STICKERS

typedef enum rift_type {
    RIFT_TYPE_TASK = 0,
    RIFT_TYPE_MEMO,
    RIFT_TYPE_ALERT
} rift_type;

typedef enum rift_status {
    RIFT_STATUS_ACTIVE = 0,
    RIFT_STATUS_ARCHIVED,
    RIFT_STATUS_CRYSTALLIZED
} rift_status;

typedef enum rift_result {
    RIFT_OK = 0,
    RIFT_INVALID_ARGUMENT,
    RIFT_INVALID_STICKER,
    RIFT_DUPLICATE_ID,
    RIFT_NOT_FOUND,
    RIFT_LIMIT_REACHED,
    RIFT_INVALID_TRANSITION,
    RIFT_BUFFER_TOO_SMALL,
    RIFT_IO_ERROR,
    RIFT_CORRUPT_STORE
} rift_result;

typedef struct rift_sticker {
    char id[RIFT_ID_CAP];
    char title[RIFT_TITLE_CAP];
    char body[RIFT_BODY_CAP];
    char tags[RIFT_MAX_TAGS][RIFT_TAG_CAP];
    uint64_t created_ms;
    uint64_t updated_ms;
    uint64_t due_epoch_ms;
    uint64_t half_life_ms;
    double mass;
    double position_x;
    double position_y;
    int priority;
    uint8_t tag_count;
    uint8_t type;
    uint8_t status;
} rift_sticker;

typedef struct rift_workspace {
    rift_sticker stickers[RIFT_MAX_STICKERS];
    size_t count;
    uint64_t revision;
    uint64_t last_sync_ms;
} rift_workspace;

typedef struct rift_notification {
    char sticker_id[RIFT_ID_CAP];
    char title[RIFT_TITLE_CAP];
    uint64_t due_epoch_ms;
    uint64_t computed_at_ms;
    uint64_t remaining_ms;
    uint8_t overdue;
    uint8_t urgency;
} rift_notification;

typedef struct rift_attention_projection {
    const rift_sticker *visible[RIFT_MAX_FOCUS_RESULTS];
    const rift_sticker *collapsed[RIFT_MAX_FOCUS_RESULTS];
    size_t visible_count;
    size_t collapsed_count;
    uint64_t source_revision;
} rift_attention_projection;

typedef enum rift_silence_effect {
    RIFT_EFFECT_LOCAL_USER_ACTION = 0,
    RIFT_EFFECT_ANALYTICS,
    RIFT_EFFECT_TRACKING,
    RIFT_EFFECT_TELEMETRY,
    RIFT_EFFECT_NETWORK,
    RIFT_EFFECT_NOTIFICATION,
    RIFT_EFFECT_RECOMMENDATION,
    RIFT_EFFECT_OPTIMIZATION,
    RIFT_EFFECT_BACKGROUND_AUTOMATION
} rift_silence_effect;

typedef enum rift_effect_decision {
    RIFT_EFFECT_ALLOW = 0,
    RIFT_EFFECT_SUPPRESS,
    RIFT_EFFECT_DEFER_TO_HOST
} rift_effect_decision;

typedef struct rift_silence_zone {
    uint8_t active;
} rift_silence_zone;

typedef struct rift_query {
    const char *text;
    const char *exact_tag;
    int priority_min;
    int priority_max;
    int type;   /* -1 means any */
    int status; /* -1 means any */
} rift_query;

void rift_workspace_init(rift_workspace *workspace);
rift_result rift_sticker_validate(const rift_sticker *sticker);
rift_result rift_workspace_add(rift_workspace *workspace,
                               const rift_sticker *sticker);
rift_result rift_workspace_replace(rift_workspace *workspace,
                                   const rift_sticker *sticker);
rift_result rift_workspace_transition(rift_workspace *workspace,
                                      const char *sticker_id,
                                      rift_status target,
                                      uint64_t event_time_ms);
const rift_sticker *rift_workspace_find(const rift_workspace *workspace,
                                        const char *sticker_id);
size_t rift_workspace_query(const rift_workspace *workspace,
                            const rift_query *query,
                            const rift_sticker **output,
                            size_t capacity);
/* Pure projection: visible items sort by priority, then earliest due time.
 * Pointers remain valid only while the source workspace is not mutated. */
rift_result rift_workspace_attention_project(const rift_workspace *workspace,
                                             size_t visible_limit,
                                             rift_attention_projection *projection);
rift_result rift_silence_effect_gate(const rift_silence_zone *zone,
                                    rift_silence_effect effect,
                                    uint8_t explicit_user_action,
                                    rift_effect_decision *decision);

size_t rift_workspace_notifications(const rift_workspace *workspace,
                                    uint64_t now_ms,
                                    uint64_t horizon_ms,
                                    rift_notification *output,
                                    size_t capacity);
/* Versioned local Capsule persistence. Load is fail-closed and transactional. */
rift_result rift_workspace_save(const char *path, const rift_workspace *workspace);
rift_result rift_workspace_load(const char *path, rift_workspace *workspace);
const char *rift_result_name(rift_result result);

#ifdef __cplusplus
}
#endif

#endif
