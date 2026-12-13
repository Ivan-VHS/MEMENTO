#ifdef NDEBUG
#undef NDEBUG
#endif

#include "memento/rift.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static rift_sticker make_sticker(const char *id, const char *title,
                                 uint64_t due, int priority)
{
    rift_sticker sticker;
    memset(&sticker, 0, sizeof(sticker));
    (void)snprintf(sticker.id, sizeof(sticker.id), "%s", id);
    (void)snprintf(sticker.title, sizeof(sticker.title), "%s", title);
    (void)snprintf(sticker.body, sizeof(sticker.body), "%s", "C11 RIFT test record");
    (void)snprintf(sticker.tags[0], sizeof(sticker.tags[0]), "%s", "work");
    sticker.tag_count = 1u;
    sticker.type = (uint8_t)RIFT_TYPE_TASK;
    sticker.status = (uint8_t)RIFT_STATUS_ACTIVE;
    sticker.priority = priority;
    sticker.created_ms = 100u;
    sticker.updated_ms = 100u;
    sticker.due_epoch_ms = due;
    sticker.mass = 1.0;
    return sticker;
}

int main(void)
{
    static rift_workspace workspace;
    rift_sticker first = make_sticker("task-1", "Review release", 200u, 9);
    rift_sticker second = make_sticker("memo-1", "Capture design", 0u, 3);
    const rift_sticker *matches[RIFT_MAX_RESULTS];
    rift_notification notices[RIFT_MAX_RESULTS];
    rift_query query = {"release", "work", 8, 10, -1, RIFT_STATUS_ACTIVE};
    size_t count;

    rift_workspace_init(&workspace);
    assert(rift_workspace_add(&workspace, &first) == RIFT_OK);
    assert(rift_workspace_add(&workspace, &first) == RIFT_DUPLICATE_ID);
    assert(rift_workspace_add(&workspace, &second) == RIFT_OK);
    assert(workspace.revision == 2u);

    count = rift_workspace_query(&workspace, &query, matches, RIFT_MAX_RESULTS);
    assert(count == 1u);
    assert(strcmp(matches[0]->id, "task-1") == 0);

    count = rift_workspace_notifications(&workspace, 150u, 100u,
                                         notices, RIFT_MAX_RESULTS);
    assert(count == 1u);
    assert(notices[0].remaining_ms == 50u);
    assert(notices[0].overdue == 0u);

    assert(rift_workspace_transition(&workspace, "task-1",
        RIFT_STATUS_ARCHIVED, 160u) == RIFT_OK);
    assert(rift_workspace_transition(&workspace, "task-1",
        RIFT_STATUS_ACTIVE, 170u) == RIFT_OK);
    assert(rift_workspace_transition(&workspace, "task-1",
        RIFT_STATUS_CRYSTALLIZED, 180u) == RIFT_OK);
    assert(rift_workspace_transition(&workspace, "task-1",
        RIFT_STATUS_ACTIVE, 190u) == RIFT_INVALID_TRANSITION);
    assert(rift_workspace_replace(&workspace, &first) == RIFT_INVALID_TRANSITION);

    first.priority = 11;
    assert(rift_sticker_validate(&first) == RIFT_INVALID_STICKER);

    {
        rift_attention_projection projection;
        rift_silence_zone zone = {1u};
        rift_effect_decision decision = RIFT_EFFECT_DEFER_TO_HOST;
        rift_sticker urgent = make_sticker("task-urgent", "Urgent task", 190u, 10);
        rift_sticker low = make_sticker("task-low", "Low priority task", 0u, 1);

        assert(rift_workspace_add(&workspace, &low) == RIFT_OK);
        assert(rift_workspace_add(&workspace, &urgent) == RIFT_OK);
        assert(rift_workspace_attention_project(&workspace, 1u, &projection) == RIFT_OK);
        assert(projection.source_revision == workspace.revision);
        assert(projection.visible_count == 1u && projection.collapsed_count == 2u);
        assert(strcmp(projection.visible[0]->id, "task-urgent") == 0);
        assert(strcmp(projection.collapsed[0]->id, "task-1") == 0);
        assert(strcmp(projection.collapsed[1]->id, "task-low") == 0);
        assert(rift_workspace_attention_project(&workspace, 0u, &projection) == RIFT_INVALID_ARGUMENT);

        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_NOTIFICATION, 0u, &decision) == RIFT_OK);
        assert(decision == RIFT_EFFECT_SUPPRESS);
        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_ANALYTICS, 1u, &decision) == RIFT_OK);
        assert(decision == RIFT_EFFECT_SUPPRESS);
        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_LOCAL_USER_ACTION, 1u, &decision) == RIFT_OK);
        assert(decision == RIFT_EFFECT_ALLOW);
        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_LOCAL_USER_ACTION, 0u, &decision) == RIFT_OK);
        assert(decision == RIFT_EFFECT_SUPPRESS);
        zone.active = 0u;
        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_NOTIFICATION, 0u, &decision) == RIFT_OK);
        assert(decision == RIFT_EFFECT_DEFER_TO_HOST);
        zone.active = 2u;
        assert(rift_silence_effect_gate(&zone, RIFT_EFFECT_NOTIFICATION, 0u, &decision) == RIFT_INVALID_ARGUMENT);
    }

    return 0;
}
