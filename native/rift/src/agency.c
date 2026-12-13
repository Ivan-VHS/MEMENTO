#include "memento/agency.h"

#include <string.h>

static bool copy_text(char *dst, size_t cap, const char *src) {
    size_t n;
    if (dst == NULL || src == NULL || cap == 0u) return false;
    n = strlen(src);
    if (n == 0u || n >= cap || strpbrk(src, "\"\\\r\n") != NULL) return false;
    memcpy(dst, src, n + 1u);
    return true;
}

void memento_agency_init(memento_agency *agency) {
    if (agency != NULL) memset(agency, 0, sizeof(*agency));
}

memento_agency_status memento_agency_merge(memento_agency *agency,
    const memento_shared_op *operation) {
    size_t i;
    if (agency == NULL || operation == NULL || !operation->present ||
        operation->key[0] == '\0' || operation->actor[0] == '\0') return MEMENTO_AGENCY_INVALID;
    for (i = 0u; i < agency->shared_count; ++i) {
        memento_shared_op *old = &agency->shared[i];
        if (strcmp(old->key, operation->key) == 0) {
            if (operation->clock > old->clock ||
                (operation->clock == old->clock && strcmp(operation->actor, old->actor) > 0))
                *old = *operation;
            return MEMENTO_AGENCY_OK;
        }
    }
    if (agency->shared_count >= MEMENTO_AGENCY_MAX) return MEMENTO_AGENCY_FULL;
    agency->shared[agency->shared_count++] = *operation;
    return MEMENTO_AGENCY_OK;
}

memento_agency_status memento_agency_receipt(memento_agency *agency,
    const memento_privacy_receipt *receipt) {
    memento_privacy_receipt *row;
    if (agency == NULL || receipt == NULL) return MEMENTO_AGENCY_INVALID;
    if (agency->receipt_count >= MEMENTO_AGENCY_MAX) return MEMENTO_AGENCY_FULL;
    row = &agency->receipts[agency->receipt_count];
    memset(row, 0, sizeof(*row));
    if (!copy_text(row->subject, sizeof(row->subject), receipt->subject) ||
        !copy_text(row->field, sizeof(row->field), receipt->field) ||
        !copy_text(row->purpose, sizeof(row->purpose), receipt->purpose) ||
        !copy_text(row->destination, sizeof(row->destination), receipt->destination))
        return MEMENTO_AGENCY_INVALID;
    row->at_ms = receipt->at_ms;
    row->present = true;
    agency->receipt_count++;
    return MEMENTO_AGENCY_OK;
}

size_t memento_agency_privacy_count(const memento_agency *agency, const char *subject) {
    size_t i, count = 0u;
    if (agency == NULL || subject == NULL) return 0u;
    for (i = 0u; i < agency->receipt_count; ++i)
        if (agency->receipts[i].present && strcmp(agency->receipts[i].subject, subject) == 0)
            count++;
    return count;
}

void memento_agency_forget_subject(memento_agency *agency, const char *subject) {
    size_t i;
    if (agency == NULL || subject == NULL) return;
    for (i = 0u; i < agency->receipt_count; ++i)
        if (agency->receipts[i].present && strcmp(agency->receipts[i].subject, subject) == 0)
            memset(&agency->receipts[i], 0, sizeof(agency->receipts[i]));
    for (i = 0u; i < agency->memory_count; ++i)
        if (agency->memory[i].present && strcmp(agency->memory[i].subject, subject) == 0)
            memset(&agency->memory[i], 0, sizeof(agency->memory[i]));
}

memento_agency_status memento_agency_remember(memento_agency *agency,
    const memento_scoped_memory *memory) {
    size_t i;
    if (agency == NULL || memory == NULL || !memory->present ||
        memory->key[0] == '\0' || memory->subject[0] == '\0' || memory->scope[0] == '\0' ||
        memory->consumer[0] == '\0') return MEMENTO_AGENCY_INVALID;
    for (i = 0u; i < agency->memory_count; ++i) {
        if (strcmp(agency->memory[i].key, memory->key) == 0) {
            agency->memory[i] = *memory;
            return MEMENTO_AGENCY_OK;
        }
    }
    if (agency->memory_count >= MEMENTO_AGENCY_MAX) return MEMENTO_AGENCY_FULL;
    agency->memory[agency->memory_count++] = *memory;
    return MEMENTO_AGENCY_OK;
}

const char *memento_agency_recall(const memento_agency *agency, const char *key,
    const char *scope, const char *consumer, uint64_t now_ms) {
    size_t i;
    if (agency == NULL || key == NULL || scope == NULL || consumer == NULL) return NULL;
    for (i = 0u; i < agency->memory_count; ++i) {
        const memento_scoped_memory *row = &agency->memory[i];
        if (row->present && strcmp(row->key, key) == 0 &&
            strcmp(row->scope, scope) == 0 && strcmp(row->consumer, consumer) == 0 &&
            now_ms <= row->expires_ms) return row->value;
    }
    return NULL;
}

memento_agency_status memento_agency_propose(memento_agent_proposal *proposal,
    const char *id, const char *action, bool irreversible) {
    if (proposal == NULL || !irreversible ||
        !copy_text(proposal->id, sizeof(proposal->id), id) ||
        !copy_text(proposal->action, sizeof(proposal->action), action)) return MEMENTO_AGENCY_INVALID;
    proposal->pending = true;
    proposal->irreversible = true;
    return MEMENTO_AGENCY_OK;
}

memento_agency_status memento_agency_confirm(memento_agent_proposal *proposal,
    bool human_confirmed) {
    if (proposal == NULL || !proposal->pending || !proposal->irreversible)
        return MEMENTO_AGENCY_INVALID;
    if (!human_confirmed) return MEMENTO_AGENCY_CONFIRM;
    proposal->pending = false;
    return MEMENTO_AGENCY_OK;
}

bool memento_agency_attention(memento_agency *agency, const char *day,
    unsigned daily_budget, bool urgent) {
    if (agency == NULL || day == NULL || day[0] == '\0') return false;
    if (strcmp(agency->attention.day, day) != 0) {
        if (!copy_text(agency->attention.day, sizeof(agency->attention.day), day)) return false;
        agency->attention.used = 0u;
    }
    if (urgent) return true;
    if (agency->attention.used >= daily_budget) return false;
    agency->attention.used++;
    return true;
}

memento_access_profile memento_agency_access_profile(bool vehicle, bool noisy,
    bool eye_fatigue, bool one_hand) {
    memento_access_profile p = {44u, 100u, false, false, false, false};
    if (vehicle || one_hand) p.minimum_target_px = 56u;
    if (eye_fatigue) { p.text_scale_percent = 125u; p.soft_contrast = true; }
    p.voice_primary = vehicle;
    p.captions = noisy;
    p.one_hand = vehicle || one_hand;
    return p;
}

memento_agency_status memento_agency_explain(memento_explanation_factor *factors,
    size_t count) {
    size_t i, j;
    if (factors == NULL && count != 0u) return MEMENTO_AGENCY_INVALID;
    for (i = 0u; i < count; ++i) {
        if (factors[i].name[0] == '\0' || factors[i].source[0] == '\0')
            return MEMENTO_AGENCY_INVALID;
        for (j = i + 1u; j < count; ++j) {
            int64_t left = factors[i].weight_milli;
            int64_t right = factors[j].weight_milli;
            if (left < 0) left = -left;
            if (right < 0) right = -right;
            if (right > left) {
                memento_explanation_factor tmp = factors[i];
                factors[i] = factors[j]; factors[j] = tmp;
            }
        }
    }
    return MEMENTO_AGENCY_OK;
}

memento_agency_status memento_agency_extension(const char *const *actions,
    size_t count, uint32_t requested, uint32_t granted, size_t max_steps) {
    static const char *const allowed[] = {
        "sticker.read", "sticker.filter", "notification.preview", "context.read"
    };
    size_t i, j;
    if ((actions == NULL && count != 0u) || count > max_steps) return MEMENTO_AGENCY_INVALID;
    if ((requested & granted) != requested) return MEMENTO_AGENCY_DENIED;
    for (i = 0u; i < count; ++i) {
        bool found = false;
        for (j = 0u; j < sizeof(allowed) / sizeof(allowed[0]); ++j)
            if (strcmp(actions[i], allowed[j]) == 0) found = true;
        if (!found) return MEMENTO_AGENCY_DENIED;
    }
    return MEMENTO_AGENCY_OK;
}
