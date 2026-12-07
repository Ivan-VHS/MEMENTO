#ifndef MEMENTO_RIFT_NATIVE_BRIDGE_H
#define MEMENTO_RIFT_NATIVE_BRIDGE_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int memento_sticker_envelope_valid(const char *identifier, size_t identifier_capacity,
                                   const char *title, size_t title_capacity,
                                   const char *body, size_t body_capacity,
                                   uint8_t sticker_type, uint8_t priority, uint8_t status);
ptrdiff_t memento_find_byte(const unsigned char *bytes, size_t length, unsigned char value);
#ifdef __cplusplus
}
#endif
#endif
