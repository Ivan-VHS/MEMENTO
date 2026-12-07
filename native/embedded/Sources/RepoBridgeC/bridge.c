#include "RepoBridge.h"
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#if defined(MEMENTO_USE_X86_64_ASM) && defined(__x86_64__)
extern ptrdiff_t memento_find_byte_x86_64(const unsigned char *, size_t, int);
#endif

ptrdiff_t memento_find_byte(const unsigned char *bytes, size_t length, unsigned char value)
{
#if !defined(MEMENTO_USE_X86_64_ASM) || !defined(__x86_64__)
    size_t index;
#endif
    if (bytes == NULL || length == 0 || length > (size_t)PTRDIFF_MAX) return -1;
#if defined(MEMENTO_USE_X86_64_ASM) && defined(__x86_64__)
    return memento_find_byte_x86_64(bytes, length, (int)value);
#else
    for (index = 0; index < length; ++index) {
        if (bytes[index] == value) return (ptrdiff_t)index;
    }
    return -1;
#endif
}

static int bounded_text_valid(const char *text, size_t capacity, size_t max_length, int allow_empty)
{
    ptrdiff_t end;
    if (text == NULL || capacity < 1 || capacity > max_length + 1) return 0;
    end = memento_find_byte((const unsigned char *)text, capacity, 0);
    if (end < (allow_empty ? 0 : 1) || end < 0 || (size_t)end > max_length) return 0;
    return 1;
}

int memento_sticker_envelope_valid(const char *identifier, size_t identifier_capacity,
                                   const char *title, size_t title_capacity,
                                   const char *body, size_t body_capacity,
                                   uint8_t sticker_type, uint8_t priority, uint8_t status)
{
    if (!bounded_text_valid(identifier, identifier_capacity, 128, 0)) return 0;
    if (!bounded_text_valid(title, title_capacity, 512, 0)) return 0;
    if (!bounded_text_valid(body, body_capacity, 16384, 1)) return 0;
    if (sticker_type > 2 || priority > 10 || status > 2) return 0;
    return 1;
}

#ifdef REPO_BRIDGE_TEST_MAIN
#include <assert.h>
int main(void)
{
    assert(memento_sticker_envelope_valid("s-1", 4, "Review", 7, "", 1, 0, 5, 0));
    assert(memento_sticker_envelope_valid("s-2", 4, "Task", 5, "body", 5, 1, 10, 2));
    assert(!memento_sticker_envelope_valid("s-3", 4, "", 1, "body", 5, 1, 2, 0));
    assert(!memento_sticker_envelope_valid("s-4", 4, "Task", 5, "body", 5, 3, 2, 0));
    assert(!memento_sticker_envelope_valid("s-5", 4, "Task", 5, "body", 5, 1, 11, 0));
    return 0;
}
#endif
