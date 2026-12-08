#ifndef RIFT_NOTIFICATION_H
#define RIFT_NOTIFICATION_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { uint64_t due_epoch_ms; uint64_t now_ms; uint64_t horizon_ms; uint32_t priority; uint8_t active; } RiftReminderInput;
typedef struct { uint64_t overdue_ms; uint64_t remaining_ms; uint64_t computed_at_ms; uint64_t due_epoch_ms; uint8_t phase; uint8_t urgency; } RiftReminderProjection;
/* Returns 1 when a reminder is projected, 0 when excluded, -1 for invalid input. */
int rift_notification_project(const RiftReminderInput *input, RiftReminderProjection *output);
#ifdef __cplusplus
}
#endif
#endif