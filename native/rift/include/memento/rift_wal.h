#ifndef MEMENTO_RIFT_WAL_H
#define MEMENTO_RIFT_WAL_H

#include "memento/rift.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RIFT_WAL_PATH_CAP 512u
#define RIFT_WAL_MAX_PAYLOAD 65536u

typedef enum rift_wal_record_type {
    RIFT_WAL_UPSERT = 1,
    RIFT_WAL_TRANSITION = 2,
    RIFT_WAL_DELETE = 3,
    RIFT_WAL_CHECKPOINT = 4,
    RIFT_WAL_USER_EVENT = 5
} rift_wal_record_type;

typedef struct rift_wal {
    void *stream;
    char path[RIFT_WAL_PATH_CAP];
    uint64_t next_sequence;
    uint64_t valid_bytes;
    uint64_t record_count;
    uint8_t opened;
    uint8_t reserved[7];
} rift_wal;

typedef struct rift_wal_report {
    uint64_t records_read;
    uint64_t last_sequence;
    uint64_t valid_bytes;
    uint64_t trailing_bytes;
    uint8_t truncated_tail;
    uint8_t checksum_failure;
    uint8_t reserved[6];
} rift_wal_report;

/* Return non-zero to continue replay; zero aborts with RIFT_INVALID_TRANSITION. */
typedef int (*rift_wal_replay_fn)(
    rift_wal_record_type type,
    uint64_t sequence,
    const uint8_t *payload,
    size_t payload_size,
    void *context
);

/* Open a journal. A truncated final record is safely trimmed to the last valid byte. */
rift_result rift_wal_open(rift_wal *wal, const char *path);

/* Append one bounded event and flush it before returning. */
rift_result rift_wal_append(
    rift_wal *wal,
    rift_wal_record_type type,
    const void *payload,
    size_t payload_size,
    uint64_t *sequence_out
);

/* Request an operating-system durability barrier for the current journal. */
rift_result rift_wal_sync(rift_wal *wal);

/* Replay all complete records without mutating or repairing the source file. */
rift_result rift_wal_replay(
    const char *path,
    rift_wal_replay_fn callback,
    void *context,
    rift_wal_report *report
);

/* Close an open journal. Safe to call repeatedly. */
void rift_wal_close(rift_wal *wal);

#ifdef __cplusplus
}
#endif

#endif
