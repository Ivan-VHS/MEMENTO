#include "rift_notification.h"
#include <string.h>
enum { RIFT_PHASE_UPCOMING = 0u, RIFT_PHASE_OVERDUE = 1u };
enum { RIFT_URGENCY_SCHEDULED = 0u, RIFT_URGENCY_NORMAL = 1u, RIFT_URGENCY_HIGH = 2u, RIFT_URGENCY_CRITICAL = 3u };
int rift_notification_project(const RiftReminderInput *input, RiftReminderProjection *output)
{
    uint64_t upper_bound;
    if (!input || !output || input->active > 1u || input->priority > 10u) return -1;
    memset(output, 0, sizeof(*output));
    if (!input->active || input->due_epoch_ms == 0u) return 0;
    upper_bound = input->horizon_ms > UINT64_MAX - input->now_ms ? UINT64_MAX : input->now_ms + input->horizon_ms;
    if (input->due_epoch_ms > upper_bound) return 0;
    output->computed_at_ms = input->now_ms;
    output->due_epoch_ms = input->due_epoch_ms;
    if (input->due_epoch_ms <= input->now_ms) {
        output->phase = RIFT_PHASE_OVERDUE;
        output->overdue_ms = input->now_ms - input->due_epoch_ms;
        output->urgency = input->priority >= 9u ? RIFT_URGENCY_CRITICAL : (input->priority >= 7u ? RIFT_URGENCY_HIGH : RIFT_URGENCY_NORMAL);
    } else {
        output->phase = RIFT_PHASE_UPCOMING;
        output->remaining_ms = input->due_epoch_ms - input->now_ms;
        output->urgency = RIFT_URGENCY_SCHEDULED;
    }
    return 1;
}