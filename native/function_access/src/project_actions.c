#include "ivh/function_access.h"
#include "memento/rift.h"

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static rift_workspace g_workspace;
static int g_workspace_ready;

static void ensure_workspace(void)
{
    if (!g_workspace_ready) {
        rift_workspace_init(&g_workspace);
        g_workspace_ready = 1;
    }
}

static size_t split_fields(char *text, char **fields, size_t capacity)
{
    size_t count = 0u;
    char *cursor = text;
    if (text == NULL || fields == NULL || capacity == 0u) return 0u;
    fields[count++] = cursor;
    while (*cursor != '\0') {
        if (*cursor == '|') {
            *cursor = '\0';
            if (count >= capacity) return 0u;
            fields[count++] = cursor + 1;
        }
        ++cursor;
    }
    return count;
}

static int parse_u64(const char *text, uint64_t *value)
{
    const unsigned char *cursor = (const unsigned char *)text;
    uint64_t parsed = 0u;

    if (text == NULL || value == NULL || *cursor == '\0') return 0;
    while (*cursor != '\0') {
        uint64_t digit;
        if (*cursor < (unsigned char)'0' || *cursor > (unsigned char)'9') return 0;
        digit = (uint64_t)(*cursor - (unsigned char)'0');
        if (parsed > (UINT64_MAX - digit) / 10u) return 0;
        parsed = parsed * 10u + digit;
        ++cursor;
    }
    *value = parsed;
    return 1;
}

static int copy_text(char *destination, size_t capacity, const char *source)
{
    const size_t length = source != NULL ? strlen(source) : 0u;
    if (destination == NULL || capacity == 0u || length >= capacity) return 0;
    memcpy(destination, source != NULL ? source : "", length + 1u);
    return 1;
}

static int parse_type(const char *text, rift_type *type)
{
    if (strcmp(text, "task") == 0) *type = RIFT_TYPE_TASK;
    else if (strcmp(text, "memo") == 0) *type = RIFT_TYPE_MEMO;
    else if (strcmp(text, "alert") == 0) *type = RIFT_TYPE_ALERT;
    else return 0;
    return 1;
}

static int parse_status(const char *text, rift_status *status)
{
    if (strcmp(text, "active") == 0) *status = RIFT_STATUS_ACTIVE;
    else if (strcmp(text, "archived") == 0) *status = RIFT_STATUS_ARCHIVED;
    else if (strcmp(text, "crystallized") == 0) *status = RIFT_STATUS_CRYSTALLIZED;
    else return 0;
    return 1;
}

static int parse_tags(char *text, rift_sticker *sticker)
{
    char *cursor;
    if (text == NULL || text[0] == '\0') return 1;
    cursor = text;
    while (*cursor != '\0') {
        char *separator = strchr(cursor, ',');
        if (separator != NULL) *separator = '\0';
        if (sticker->tag_count >= RIFT_MAX_TAGS ||
            !copy_text(sticker->tags[sticker->tag_count],
                       sizeof(sticker->tags[sticker->tag_count]), cursor)) {
            return 0;
        }
        ++sticker->tag_count;
        if (separator == NULL) break;
        cursor = separator + 1;
    }
    return 1;
}

int fa_project_action_available(const char *id)
{
    return id != NULL &&
        (strcmp(id, "sticker-create") == 0 ||
         strcmp(id, "sticker-save") == 0 ||
         strcmp(id, "sticker-load") == 0 ||
         strcmp(id, "sticker-list") == 0 ||
         strcmp(id, "sticker-transition") == 0 ||
         strcmp(id, "sticker-query") == 0 ||
         strcmp(id, "sticker-notifications") == 0);
}

fa_action_result fa_project_action(const char *id, const char *request,
                                   char *output, size_t output_capacity)
{
    char buffer[4096];
    char *fields[8];
    size_t field_count;

    if (id == NULL || request == NULL || output == NULL || output_capacity == 0u) {
        return FA_ACTION_INVALID_ARGUMENT;
    }
    if (!fa_project_action_available(id)) return FA_ACTION_NOT_AVAILABLE;
    ensure_workspace();

    if (strcmp(id, "sticker-save") == 0) {
        const rift_result result = rift_workspace_save(request, &g_workspace);
        (void)snprintf(output, output_capacity,
            "Capsule save: %s; stickers: %zu; revision: %" PRIu64,
            rift_result_name(result), g_workspace.count, g_workspace.revision);
        return result == RIFT_OK ? FA_ACTION_OK : FA_ACTION_FAILED;
    }

    if (strcmp(id, "sticker-load") == 0) {
        const rift_result result = rift_workspace_load(request, &g_workspace);
        (void)snprintf(output, output_capacity,
            "Capsule load: %s; stickers: %zu; revision: %" PRIu64,
            rift_result_name(result), g_workspace.count, g_workspace.revision);
        return result == RIFT_OK ? FA_ACTION_OK : FA_ACTION_FAILED;
    }

    if (strcmp(id, "sticker-list") == 0) {
        size_t index;
        size_t used;
        (void)snprintf(output, output_capacity,
            "MEMENTO RIFT C11 workspace (Capsule save/load available).\n"
            "Stickers: %zu | Revision: %" PRIu64 "\n",
            g_workspace.count, g_workspace.revision);
        for (index = 0u; index < g_workspace.count && index < 32u; ++index) {
            const rift_sticker *sticker = &g_workspace.stickers[index];
            used = strlen(output);
            if (used >= output_capacity) return FA_ACTION_BUFFER_TOO_SMALL;
            (void)snprintf(output + used, output_capacity - used,
                "%s  [%u]  %s\n", sticker->id,
                (unsigned)sticker->status, sticker->title);
        }
        return FA_ACTION_OK;
    }

    if (strcmp(id, "sticker-notifications") == 0) {
        char time_request[128];
        char *time_fields[2];
        uint64_t now_ms;
        uint64_t horizon_ms;
        rift_notification notifications[RIFT_MAX_RESULTS];
        size_t found;
        size_t index;
        size_t used;
        if (strlen(request) >= sizeof(time_request)) {
            (void)snprintf(output, output_capacity, "Notification request exceeds 127 bytes.");
            return FA_ACTION_INVALID_ARGUMENT;
        }
        memcpy(time_request, request, strlen(request) + 1u);
        if (split_fields(time_request, time_fields, 2u) != 2u ||
            !parse_u64(time_fields[0], &now_ms) || !parse_u64(time_fields[1], &horizon_ms)) {
            (void)snprintf(output, output_capacity,
                "Usage: sticker-notifications now_ms|horizon_ms");
            return FA_ACTION_INVALID_ARGUMENT;
        }
        found = rift_workspace_notifications(&g_workspace, now_ms, horizon_ms,
                                               notifications, RIFT_MAX_RESULTS);
        if (found > RIFT_MAX_RESULTS) {
            (void)snprintf(output, output_capacity,
                "Notification count exceeded the bounded RIFT result capacity.");
            return FA_ACTION_FAILED;
        }
        (void)snprintf(output, output_capacity,
            "Deterministic RIFT notification projection: %zu item(s).\n"
            "Time is caller supplied; no clock, polling or platform notification adapter is used.\n",
            found);
        for (index = 0u; index < found; ++index) {
            used = strlen(output);
            if (used >= output_capacity) return FA_ACTION_BUFFER_TOO_SMALL;
            (void)snprintf(output + used, output_capacity - used,
                "%s  %s  due=%" PRIu64 "  %s by %" PRIu64 " ms  urgency=%u\n",
                notifications[index].sticker_id,
                notifications[index].title,
                notifications[index].due_epoch_ms,
                notifications[index].overdue ? "overdue" : "due",
                notifications[index].remaining_ms,
                (unsigned)notifications[index].urgency);
        }
        return FA_ACTION_OK;
    }

    if (strcmp(id, "sticker-query") == 0) {
        rift_query query;
        const rift_sticker *matches[RIFT_MAX_RESULTS];
        size_t found;
        size_t index;
        size_t used;
        memset(&query, 0, sizeof(query));
        query.text = request;
        query.priority_min = 0;
        query.priority_max = 10;
        query.type = -1;
        query.status = -1;
        found = rift_workspace_query(&g_workspace, &query, matches, RIFT_MAX_RESULTS);
        (void)snprintf(output, output_capacity, "RIFT query '%s': %zu result(s)\n", request, found);
        for (index = 0u; index < found && index < RIFT_MAX_RESULTS; ++index) {
            used = strlen(output);
            if (used >= output_capacity) return FA_ACTION_BUFFER_TOO_SMALL;
            (void)snprintf(output + used, output_capacity - used,
                "%s  %s\n", matches[index]->id, matches[index]->title);
        }
        return FA_ACTION_OK;
    }

    if (strlen(request) >= sizeof(buffer)) {
        (void)snprintf(output, output_capacity, "Request exceeds 4095 bytes.");
        return FA_ACTION_INVALID_ARGUMENT;
    }
    memcpy(buffer, request, strlen(request) + 1u);
    field_count = split_fields(buffer, fields, sizeof(fields) / sizeof(fields[0]));

    if (strcmp(id, "sticker-create") == 0) {
        rift_sticker sticker;
        rift_type type;
        uint64_t priority;
        uint64_t created_ms;
        uint64_t due_ms;
        memset(&sticker, 0, sizeof(sticker));
        if (field_count != 8u || !parse_type(fields[3], &type) ||
            !parse_u64(fields[4], &priority) || priority > 10u ||
            !parse_u64(fields[5], &created_ms) ||
            !parse_u64(fields[6], &due_ms) ||
            !copy_text(sticker.id, sizeof(sticker.id), fields[0]) ||
            !copy_text(sticker.title, sizeof(sticker.title), fields[1]) ||
            !copy_text(sticker.body, sizeof(sticker.body), fields[2])) {
            (void)snprintf(output, output_capacity,
                "Usage: sticker-create id|title|body|task/memo/alert|priority-0..10|created_ms|due_ms|tag1,tag2");
            return FA_ACTION_INVALID_ARGUMENT;
        }
        if (!parse_tags(fields[7], &sticker)) {
            (void)snprintf(output, output_capacity, "Tags exceed the RIFT bounded contract.");
            return FA_ACTION_INVALID_ARGUMENT;
        }
        sticker.type = (uint8_t)type;
        sticker.status = RIFT_STATUS_ACTIVE;
        sticker.priority = (int)priority;
        sticker.created_ms = created_ms;
        sticker.updated_ms = created_ms;
        sticker.due_epoch_ms = due_ms;
        sticker.mass = 1.0;
        {
            const rift_result result = rift_workspace_add(&g_workspace, &sticker);
            (void)snprintf(output, output_capacity,
                "sticker-create: %s; workspace revision: %" PRIu64,
                rift_result_name(result), g_workspace.revision);
            return result == RIFT_OK ? FA_ACTION_OK : FA_ACTION_FAILED;
        }
    }

    if (strcmp(id, "sticker-transition") == 0) {
        rift_status target;
        uint64_t event_ms;
        rift_result result;
        if (field_count != 3u || !parse_status(fields[1], &target) ||
            !parse_u64(fields[2], &event_ms)) {
            (void)snprintf(output, output_capacity,
                "Usage: sticker-transition sticker_id|active/archived/crystallized|event_ms");
            return FA_ACTION_INVALID_ARGUMENT;
        }
        result = rift_workspace_transition(&g_workspace, fields[0], target, event_ms);
        (void)snprintf(output, output_capacity,
            "sticker-transition: %s; workspace revision: %" PRIu64,
            rift_result_name(result), g_workspace.revision);
        return result == RIFT_OK ? FA_ACTION_OK : FA_ACTION_FAILED;
    }

    return FA_ACTION_NOT_AVAILABLE;
}
