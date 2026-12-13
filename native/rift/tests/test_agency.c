#include "memento/agency.h"

#include <assert.h>
#include <string.h>

int main(void) {
    memento_agency agency;
    memento_shared_op shared_a = {0}, shared_b = {0};
    memento_privacy_receipt receipt = {"s1", "task-context", "reminder-preview", "local", 10u, true};
    memento_scoped_memory memory = {"workspace", "release", "s1", "project-1", "memento", 100u, true};
    memento_agent_proposal proposal = {0};
    memento_access_profile profile;
    const char *extension[] = {"sticker.read", "notification.preview"};

    memento_agency_init(&agency);
    strcpy(shared_a.key, "task-1"); strcpy(shared_a.value, "draft-A");
    strcpy(shared_a.actor, "amy"); shared_a.clock = 4u; shared_a.present = true;
    shared_b = shared_a; strcpy(shared_b.value, "draft-B"); strcpy(shared_b.actor, "zoe");
    assert(memento_agency_merge(&agency, &shared_a) == MEMENTO_AGENCY_OK);
    assert(memento_agency_merge(&agency, &shared_b) == MEMENTO_AGENCY_OK);
    assert(strcmp(agency.shared[0].value, "draft-B") == 0);

    assert(memento_agency_receipt(&agency, &receipt) == MEMENTO_AGENCY_OK);
    assert(memento_agency_privacy_count(&agency, "s1") == 1u);
    assert(memento_agency_remember(&agency, &memory) == MEMENTO_AGENCY_OK);
    assert(strcmp(memento_agency_recall(&agency, "workspace", "project-1", "memento", 50u), "release") == 0);
    assert(memento_agency_recall(&agency, "workspace", "other", "memento", 50u) == NULL);

    assert(memento_agency_propose(&proposal, "p1", "share-list", true) == MEMENTO_AGENCY_OK);
    assert(memento_agency_confirm(&proposal, false) == MEMENTO_AGENCY_CONFIRM);
    assert(memento_agency_confirm(&proposal, true) == MEMENTO_AGENCY_OK);

    profile = memento_agency_access_profile(true, true, true, true);
    assert(profile.minimum_target_px >= 56u && profile.voice_primary && profile.captions);

    assert(memento_agency_attention(&agency, "day-1", 1u, false));
    assert(!memento_agency_attention(&agency, "day-1", 1u, false));
    assert(memento_agency_attention(&agency, "day-1", 1u, true));

    assert(memento_agency_extension(extension, 2u, MEMENTO_AGENCY_RIGHT_READ,
                                    MEMENTO_AGENCY_RIGHT_READ, 8u) == MEMENTO_AGENCY_OK);
    memento_agency_forget_subject(&agency, "s1");
    assert(memento_agency_privacy_count(&agency, "s1") == 0u);
    assert(memento_agency_recall(&agency, "workspace", "project-1", "memento", 50u) == NULL);
    return 0;
}
