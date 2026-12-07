#ifdef NDEBUG
#undef NDEBUG
#endif

#include "ivh/function_access.h"

#include <assert.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

int main(void)
{
    size_t count = 0u;
    const fa_item *items = fa_registry_items(&count);
    const fa_item *matches[8];
    char output[512];

    assert(fa_registry_validate());
    assert(items != NULL);
    assert(count > 0u);
    assert(fa_registry_find(items[0].id) == &items[0]);
    assert(fa_registry_find(NULL) == NULL);
    assert(fa_registry_find("ivh-id-that-does-not-exist") == NULL);
    assert(fa_registry_find_matches("", matches, 8u) == count);
    assert(fa_registry_find_matches("this-string-should-not-match", matches, 8u) == 0u);
    assert(strcmp(fa_status_name(FA_STATUS_C_NATIVE), "c-native") == 0);
    assert(strcmp(fa_route_name(FA_ROUTE_NONE), "none") == 0);
    assert(fa_registry_action_available("sticker-create") == 1);
    assert(fa_registry_action_available("sticker-save") == 1);
    assert(fa_registry_action_available("sticker-load") == 1);
    assert(fa_registry_action_available("sticker-notifications") == 1);
    assert(fa_registry_action_available("ivh-id-that-does-not-exist") == 0);
    assert(fa_registry_execute("ivh-id-that-does-not-exist", "", output,
                               sizeof(output)) == FA_ACTION_NOT_FOUND);
    assert(strstr(output, "Unknown function ID") != NULL);

    (void)remove("function-access-capsule.bin");
    (void)remove("function-access-capsule.bin.tmp");
    assert(fa_registry_execute("sticker-create",
        "task-1|Review native work|Verify C access actions|task|8|100|200|native,test",
        output, sizeof(output)) == FA_ACTION_OK);
    assert(fa_registry_execute("sticker-save", "function-access-capsule.bin",
        output, sizeof(output)) == FA_ACTION_OK);
    assert(strstr(output, "Capsule save: ok") != NULL);
    assert(fa_registry_execute("sticker-create",
        "task-2|Temporary second task|Should be removed by reload|memo|5|300|0|temporary",
        output, sizeof(output)) == FA_ACTION_OK);
    assert(fa_registry_execute("sticker-load", "function-access-capsule.bin",
        output, sizeof(output)) == FA_ACTION_OK);
    assert(fa_registry_execute("sticker-list", "", output, sizeof(output)) == FA_ACTION_OK);
    assert(strstr(output, "task-1") != NULL);
    assert(strstr(output, "task-2") == NULL);
    (void)remove("function-access-capsule.bin");
    (void)remove("function-access-capsule.bin.tmp");
    assert(fa_registry_execute("sticker-notifications", "300|1000",
        output, sizeof(output)) == FA_ACTION_OK);
    assert(strstr(output, "task-1") != NULL);
    assert(strstr(output, "overdue") != NULL);
    assert(fa_registry_execute("sticker-notifications", "-1|1000",
        output, sizeof(output)) == FA_ACTION_INVALID_ARGUMENT);
    assert(fa_registry_execute("sticker-notifications",
        "18446744073709551616|1000", output, sizeof(output)) == FA_ACTION_INVALID_ARGUMENT);
    return 0;
}
