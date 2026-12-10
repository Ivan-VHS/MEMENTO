#ifdef NDEBUG
#undef NDEBUG
#endif

#include "memento/rift_wal.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *test_open_file(const char *path, const char *mode)
{
#ifdef _WIN32
    FILE *stream = NULL;
    if (fopen_s(&stream, path, mode) != 0) return NULL;
    return stream;
#else
    return fopen(path, mode);
#endif
}

typedef struct replay_state {
    size_t count;
    uint64_t last_sequence;
    char last_payload[64];
} replay_state;

static int collect(
    rift_wal_record_type type,
    uint64_t sequence,
    const uint8_t *payload,
    size_t payload_size,
    void *context
)
{
    replay_state *state = (replay_state *)context;
    assert(type >= RIFT_WAL_UPSERT && type <= RIFT_WAL_USER_EVENT);
    assert(sequence == state->last_sequence + 1u);
    assert(payload_size < sizeof(state->last_payload));
    if (payload_size != 0u) {
        memcpy(state->last_payload, payload, payload_size);
        state->last_payload[payload_size] = '\0';
    }
    state->last_sequence = sequence;
    ++state->count;
    return 1;
}

static void append_tail(const char *path)
{
    FILE *file = test_open_file(path, "ab");
    assert(file != NULL);
    assert(fwrite("RI", 1u, 2u, file) == 2u);
    assert(fclose(file) == 0);
}

static void corrupt_payload(const char *source, const char *destination)
{
    FILE *input = test_open_file(source, "rb");
    FILE *output = test_open_file(destination, "wb");
    int value;
    long index = 0;
    assert(input != NULL && output != NULL);
    while ((value = fgetc(input)) != EOF) {
        if (index == 30) value ^= 0x20;
        assert(fputc(value, output) != EOF);
        ++index;
    }
    assert(fclose(input) == 0);
    assert(fclose(output) == 0);
}

int main(void)
{
    const char *path = "rift-wal-contract-test.bin";
    const char *corrupt_path = "rift-wal-corrupt-test.bin";
    const char first[] = "create:task-1";
    const char second[] = "transition:task-1:archived";
    const char third[] = "recovered:task-1";
    rift_wal wal;
    rift_wal_report report;
    replay_state replay = {0u, 0u, {0}};
    uint64_t sequence = 0u;

    (void)remove(path);
    (void)remove(corrupt_path);
    memset(&wal, 0, sizeof(wal));

    assert(rift_wal_open(&wal, path) == RIFT_OK);
    assert(wal.next_sequence == 1u);
    assert(rift_wal_append(&wal, RIFT_WAL_UPSERT, first,
                           sizeof(first) - 1u, &sequence) == RIFT_OK);
    assert(sequence == 1u);
    assert(rift_wal_append(&wal, RIFT_WAL_TRANSITION, second,
                           sizeof(second) - 1u, &sequence) == RIFT_OK);
    assert(sequence == 2u);
    assert(rift_wal_sync(&wal) == RIFT_OK);
    assert(wal.record_count == 2u);
    rift_wal_close(&wal);
    rift_wal_close(&wal);

    append_tail(path);
    memset(&replay, 0, sizeof(replay));
    assert(rift_wal_replay(path, collect, &replay, &report) == RIFT_OK);
    assert(report.truncated_tail == 1u);
    assert(report.records_read == 2u);
    assert(replay.last_sequence == 2u);

    assert(rift_wal_open(&wal, path) == RIFT_OK);
    assert(wal.next_sequence == 3u);
    assert(wal.record_count == 2u);
    assert(rift_wal_append(&wal, RIFT_WAL_CHECKPOINT, third,
                           sizeof(third) - 1u, &sequence) == RIFT_OK);
    assert(sequence == 3u);
    rift_wal_close(&wal);

    memset(&replay, 0, sizeof(replay));
    assert(rift_wal_replay(path, collect, &replay, &report) == RIFT_OK);
    assert(report.records_read == 3u);
    assert(report.last_sequence == 3u);
    assert(strcmp(replay.last_payload, third) == 0);
    assert(report.truncated_tail == 0u);

    corrupt_payload(path, corrupt_path);
    memset(&replay, 0, sizeof(replay));
    assert(rift_wal_replay(corrupt_path, collect, &replay, &report) == RIFT_CORRUPT_STORE);
    assert(report.checksum_failure == 1u);

    assert(rift_wal_open(&wal, corrupt_path) == RIFT_CORRUPT_STORE);
    assert(wal.opened == 0u);
    assert(rift_wal_append(&wal, RIFT_WAL_USER_EVENT, first,
                           sizeof(first) - 1u, NULL) == RIFT_INVALID_ARGUMENT);

    (void)remove(path);
    (void)remove(corrupt_path);
    puts("MEMENTO RIFT WAL contracts passed.");
    return 0;
}
