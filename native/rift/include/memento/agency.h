#ifndef MEMENTO_AGENCY_H
#define MEMENTO_AGENCY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MEMENTO_AGENCY_TEXT 48u
#define MEMENTO_AGENCY_MAX 32u
#define MEMENTO_AGENCY_RIGHT_READ  0x01u
#define MEMENTO_AGENCY_RIGHT_SHARE 0x02u
#define MEMENTO_AGENCY_RIGHT_EXPORT 0x04u

typedef enum {
    MEMENTO_AGENCY_OK = 0,
    MEMENTO_AGENCY_INVALID,
    MEMENTO_AGENCY_DENIED,
    MEMENTO_AGENCY_CONFIRM,
    MEMENTO_AGENCY_FULL,
    MEMENTO_AGENCY_NOT_FOUND
} memento_agency_status;

typedef struct {
    char key[MEMENTO_AGENCY_TEXT];
    char value[MEMENTO_AGENCY_TEXT];
    char actor[MEMENTO_AGENCY_TEXT];
    uint64_t clock;
    bool present;
} memento_shared_op;

typedef struct {
    char subject[MEMENTO_AGENCY_TEXT];
    char field[MEMENTO_AGENCY_TEXT];
    char purpose[MEMENTO_AGENCY_TEXT];
    char destination[MEMENTO_AGENCY_TEXT];
    uint64_t at_ms;
    bool present;
} memento_privacy_receipt;

typedef struct {
    char key[MEMENTO_AGENCY_TEXT];
    char value[MEMENTO_AGENCY_TEXT];
    char subject[MEMENTO_AGENCY_TEXT];
    char scope[MEMENTO_AGENCY_TEXT];
    char consumer[MEMENTO_AGENCY_TEXT];
    uint64_t expires_ms;
    bool present;
} memento_scoped_memory;

typedef struct {
    char id[MEMENTO_AGENCY_TEXT];
    char action[MEMENTO_AGENCY_TEXT];
    bool pending;
    bool irreversible;
} memento_agent_proposal;

typedef struct {
    char name[MEMENTO_AGENCY_TEXT];
    char source[MEMENTO_AGENCY_TEXT];
    int32_t weight_milli;
} memento_explanation_factor;

typedef struct {
    unsigned minimum_target_px;
    unsigned text_scale_percent;
    bool voice_primary;
    bool captions;
    bool one_hand;
    bool soft_contrast;
} memento_access_profile;

typedef struct {
    char day[MEMENTO_AGENCY_TEXT];
    unsigned used;
} memento_attention_state;

typedef struct {
    memento_shared_op shared[MEMENTO_AGENCY_MAX];
    size_t shared_count;
    memento_privacy_receipt receipts[MEMENTO_AGENCY_MAX];
    size_t receipt_count;
    memento_scoped_memory memory[MEMENTO_AGENCY_MAX];
    size_t memory_count;
    memento_attention_state attention;
} memento_agency;

void memento_agency_init(memento_agency *agency);
memento_agency_status memento_agency_merge(memento_agency *agency,
    const memento_shared_op *operation);
memento_agency_status memento_agency_receipt(memento_agency *agency,
    const memento_privacy_receipt *receipt);
size_t memento_agency_privacy_count(const memento_agency *agency, const char *subject);
void memento_agency_forget_subject(memento_agency *agency, const char *subject);
memento_agency_status memento_agency_remember(memento_agency *agency,
    const memento_scoped_memory *memory);
const char *memento_agency_recall(const memento_agency *agency, const char *key,
    const char *scope, const char *consumer, uint64_t now_ms);
memento_agency_status memento_agency_propose(memento_agent_proposal *proposal,
    const char *id, const char *action, bool irreversible);
memento_agency_status memento_agency_confirm(memento_agent_proposal *proposal,
    bool human_confirmed);
bool memento_agency_attention(memento_agency *agency, const char *day,
    unsigned daily_budget, bool urgent);
memento_access_profile memento_agency_access_profile(bool vehicle, bool noisy,
    bool eye_fatigue, bool one_hand);
memento_agency_status memento_agency_explain(memento_explanation_factor *factors,
    size_t count);
memento_agency_status memento_agency_extension(const char *const *actions,
    size_t count, uint32_t requested, uint32_t granted, size_t max_steps);

#endif
