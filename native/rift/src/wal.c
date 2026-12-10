#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "memento/rift_wal.h"

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <io.h>
#else
#include <sys/types.h>
#include <unistd.h>
#endif

#define WAL_HEADER_SIZE 28u
#define WAL_VERSION 1u

static FILE *wal_open_file(const char *path, const char *mode)
{
#ifdef _WIN32
    FILE *stream = NULL;
    if (fopen_s(&stream, path, mode) != 0) return NULL;
    return stream;
#else
    return fopen(path, mode);
#endif
}
static const uint8_t WAL_MAGIC[8] = {'R', 'I', 'F', 'T', 'W', 'A', 'L', '1'};

static uint16_t read_u16(const uint8_t *bytes)
{
    return (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8u));
}

static uint32_t read_u32(const uint8_t *bytes)
{
    return (uint32_t)bytes[0] |
        ((uint32_t)bytes[1] << 8u) |
        ((uint32_t)bytes[2] << 16u) |
        ((uint32_t)bytes[3] << 24u);
}

static uint64_t read_u64(const uint8_t *bytes)
{
    return (uint64_t)read_u32(bytes) |
        ((uint64_t)read_u32(bytes + 4u) << 32u);
}

static void write_u16(uint8_t *bytes, uint16_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8u);
}

static void write_u32(uint8_t *bytes, uint32_t value)
{
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8u);
    bytes[2] = (uint8_t)(value >> 16u);
    bytes[3] = (uint8_t)(value >> 24u);
}

static void write_u64(uint8_t *bytes, uint64_t value)
{
    write_u32(bytes, (uint32_t)value);
    write_u32(bytes + 4u, (uint32_t)(value >> 32u));
}

static uint32_t crc32_update(uint32_t crc, const uint8_t *bytes, size_t length)
{
    size_t index;
    for (index = 0u; index < length; ++index) {
        unsigned bit;
        crc ^= (uint32_t)bytes[index];
        for (bit = 0u; bit < 8u; ++bit) {
            const uint32_t mask = (uint32_t)-(int32_t)(crc & 1u);
            crc = (crc >> 1u) ^ (UINT32_C(0xedb88320) & mask);
        }
    }
    return crc;
}

static uint32_t record_crc(const uint8_t header[WAL_HEADER_SIZE],
                           const uint8_t *payload, size_t payload_size)
{
    uint32_t crc = UINT32_MAX;
    crc = crc32_update(crc, header, 24u);
    if (payload_size != 0u) crc = crc32_update(crc, payload, payload_size);
    return ~crc;
}

static int valid_record_type(uint16_t type)
{
    return type >= (uint16_t)RIFT_WAL_UPSERT &&
           type <= (uint16_t)RIFT_WAL_USER_EVENT;
}

static int truncate_at(FILE *stream, uint64_t offset)
{
#ifdef _WIN32
    const int descriptor = _fileno(stream);
    if (descriptor < 0 || offset > (uint64_t)INT64_MAX ||
        _chsize_s(descriptor, (__int64)offset) != 0) return 0;
#else
    const int descriptor = fileno(stream);
    if (descriptor < 0 || offset > (uint64_t)INT64_MAX ||
        ftruncate(descriptor, (off_t)offset) != 0) return 0;
#endif
    return fflush(stream) == 0;
}

static rift_result scan_stream(FILE *stream, rift_wal_report *report,
                               int repair_tail, uint64_t *next_sequence)
{
    uint8_t header[WAL_HEADER_SIZE];
    uint8_t payload[RIFT_WAL_MAX_PAYLOAD];
    uint64_t offset = 0u;
    uint64_t last_sequence = 0u;
    uint64_t records = 0u;
    rift_wal_report local;
    memset(&local, 0, sizeof(local));

    if (stream == NULL) return RIFT_INVALID_ARGUMENT;
    if (fseek(stream, 0L, SEEK_SET) != 0) return RIFT_IO_ERROR;
    for (;;) {
        const size_t got = fread(header, 1u, sizeof(header), stream);
        if (got == 0u) {
            if (ferror(stream) != 0) return RIFT_IO_ERROR;
            break;
        }
        if (got < sizeof(header)) {
            local.truncated_tail = 1u;
            local.trailing_bytes = (uint64_t)got;
            break;
        }
        if (memcmp(header, WAL_MAGIC, sizeof(WAL_MAGIC)) != 0 ||
            read_u16(header + 8u) != WAL_VERSION ||
            !valid_record_type(read_u16(header + 10u))) {
            local.checksum_failure = 1u;
            if (report != NULL) *report = local;
            return RIFT_CORRUPT_STORE;
        }
        const uint32_t payload_size = read_u32(header + 12u);
        const uint64_t sequence = read_u64(header + 16u);
        const uint32_t expected_crc = read_u32(header + 24u);
        if (payload_size > RIFT_WAL_MAX_PAYLOAD || sequence == 0u ||
            sequence != last_sequence + 1u) {
            local.checksum_failure = 1u;
            if (report != NULL) *report = local;
            return RIFT_CORRUPT_STORE;
        }
        if (payload_size != 0u) {
            const size_t payload_read = fread(payload, 1u, payload_size, stream);
            if (payload_read < payload_size) {
                local.truncated_tail = 1u;
                local.trailing_bytes = (uint64_t)WAL_HEADER_SIZE + payload_read;
                break;
            }
        }
        if (record_crc(header, payload, payload_size) != expected_crc) {
            local.checksum_failure = 1u;
            if (report != NULL) *report = local;
            return RIFT_CORRUPT_STORE;
        }
        offset += (uint64_t)WAL_HEADER_SIZE + payload_size;
        last_sequence = sequence;
        ++records;
    }

    local.records_read = records;
    local.last_sequence = last_sequence;
    local.valid_bytes = offset;
    if (local.truncated_tail != 0u && repair_tail != 0) {
        if (!truncate_at(stream, offset)) return RIFT_IO_ERROR;
        local.trailing_bytes = 0u;
        local.truncated_tail = 0u;
    }
    if (report != NULL) *report = local;
    if (next_sequence != NULL) *next_sequence = last_sequence + 1u;
    if (fseek(stream, 0L, SEEK_END) != 0) return RIFT_IO_ERROR;
    return RIFT_OK;
}

static int valid_path(const char *path)
{
    size_t length = 0u;
    if (path == NULL) return 0;
    while (length < RIFT_WAL_PATH_CAP && path[length] != '\0') ++length;
    return length > 0u && length < RIFT_WAL_PATH_CAP;
}

rift_result rift_wal_open(rift_wal *wal, const char *path)
{
    FILE *stream;
    uint64_t next_sequence = 1u;
    rift_wal_report report;
    rift_result status;
    if (wal == NULL || !valid_path(path)) return RIFT_INVALID_ARGUMENT;
    memset(wal, 0, sizeof(*wal));
    stream = wal_open_file(path, "r+b");
    if (stream == NULL) stream = wal_open_file(path, "w+b");
    if (stream == NULL) return RIFT_IO_ERROR;
    status = scan_stream(stream, &report, 1, &next_sequence);
    if (status != RIFT_OK) {
        (void)fclose(stream);
        return status;
    }
    wal->stream = stream;
    (void)snprintf(wal->path, sizeof(wal->path), "%s", path);
    wal->next_sequence = next_sequence;
    wal->valid_bytes = report.valid_bytes;
    wal->record_count = report.records_read;
    wal->opened = 1u;
    return RIFT_OK;
}

rift_result rift_wal_append(
    rift_wal *wal,
    rift_wal_record_type type,
    const void *payload,
    size_t payload_size,
    uint64_t *sequence_out
)
{
    uint8_t header[WAL_HEADER_SIZE];
    FILE *stream;
    uint32_t crc;
    uint64_t sequence;
    if (wal == NULL || wal->opened == 0u || wal->stream == NULL ||
        !valid_record_type((uint16_t)type) ||
        (payload_size != 0u && payload == NULL)) return RIFT_INVALID_ARGUMENT;
    if (payload_size > RIFT_WAL_MAX_PAYLOAD) return RIFT_LIMIT_REACHED;
    if (wal->next_sequence == 0u || wal->next_sequence == UINT64_MAX) {
        return RIFT_LIMIT_REACHED;
    }
    stream = (FILE *)wal->stream;
    sequence = wal->next_sequence;
    memset(header, 0, sizeof(header));
    memcpy(header, WAL_MAGIC, sizeof(WAL_MAGIC));
    write_u16(header + 8u, WAL_VERSION);
    write_u16(header + 10u, (uint16_t)type);
    write_u32(header + 12u, (uint32_t)payload_size);
    write_u64(header + 16u, sequence);
    crc = record_crc(header, (const uint8_t *)payload, payload_size);
    write_u32(header + 24u, crc);

    if (fseek(stream, 0L, SEEK_END) != 0 ||
        fwrite(header, 1u, sizeof(header), stream) != sizeof(header) ||
        (payload_size != 0u &&
         fwrite(payload, 1u, payload_size, stream) != payload_size) ||
        fflush(stream) != 0) {
        clearerr(stream);
        if (truncate_at(stream, wal->valid_bytes) == 0) {
            /* The journal can no longer guarantee an append boundary. */
            wal->opened = 0u;
            (void)fclose(stream);
            wal->stream = NULL;
        }
        return RIFT_IO_ERROR;
    }
    wal->valid_bytes += (uint64_t)WAL_HEADER_SIZE + payload_size;
    ++wal->record_count;
    ++wal->next_sequence;
    if (sequence_out != NULL) *sequence_out = sequence;
    return RIFT_OK;
}

rift_result rift_wal_sync(rift_wal *wal)
{
    FILE *stream;
    if (wal == NULL || wal->opened == 0u || wal->stream == NULL) {
        return RIFT_INVALID_ARGUMENT;
    }
    stream = (FILE *)wal->stream;
    if (fflush(stream) != 0) return RIFT_IO_ERROR;
#ifdef _WIN32
    if (_commit(_fileno(stream)) != 0) return RIFT_IO_ERROR;
#else
    if (fsync(fileno(stream)) != 0) return RIFT_IO_ERROR;
#endif
    return RIFT_OK;
}

rift_result rift_wal_replay(
    const char *path,
    rift_wal_replay_fn callback,
    void *context,
    rift_wal_report *report
)
{
    FILE *stream;
    uint8_t header[WAL_HEADER_SIZE];
    uint8_t payload[RIFT_WAL_MAX_PAYLOAD];
    rift_wal_report local;
    uint64_t expected_sequence = 1u;
    uint64_t offset = 0u;
    memset(&local, 0, sizeof(local));
    if (!valid_path(path) || callback == NULL || report == NULL) {
        return RIFT_INVALID_ARGUMENT;
    }
    stream = wal_open_file(path, "rb");
    if (stream == NULL) return RIFT_IO_ERROR;
    for (;;) {
        size_t got = fread(header, 1u, sizeof(header), stream);
        if (got == 0u) {
            if (ferror(stream) != 0) {
                (void)fclose(stream);
                return RIFT_IO_ERROR;
            }
            break;
        }
        if (got < sizeof(header)) {
            local.truncated_tail = 1u;
            local.trailing_bytes = (uint64_t)got;
            break;
        }
        const uint16_t type = read_u16(header + 10u);
        const uint32_t size = read_u32(header + 12u);
        const uint64_t sequence = read_u64(header + 16u);
        const uint32_t expected_crc = read_u32(header + 24u);
        if (memcmp(header, WAL_MAGIC, sizeof(WAL_MAGIC)) != 0 ||
            read_u16(header + 8u) != WAL_VERSION || !valid_record_type(type) ||
            size > RIFT_WAL_MAX_PAYLOAD || sequence != expected_sequence) {
            local.checksum_failure = 1u;
            *report = local;
            (void)fclose(stream);
            return RIFT_CORRUPT_STORE;
        }
        if (size != 0u) {
            const size_t payload_read = fread(payload, 1u, size, stream);
            if (payload_read < size) {
                local.truncated_tail = 1u;
                local.trailing_bytes = (uint64_t)WAL_HEADER_SIZE + payload_read;
                break;
            }
        }
        if (record_crc(header, payload, size) != expected_crc) {
            local.checksum_failure = 1u;
            *report = local;
            (void)fclose(stream);
            return RIFT_CORRUPT_STORE;
        }
        if (!callback((rift_wal_record_type)type, sequence, payload, size, context)) {
            *report = local;
            (void)fclose(stream);
            return RIFT_INVALID_TRANSITION;
        }
        offset += (uint64_t)WAL_HEADER_SIZE + size;
        local.records_read += 1u;
        local.last_sequence = sequence;
        expected_sequence += 1u;
    }
    local.valid_bytes = offset;
    *report = local;
    (void)fclose(stream);
    return RIFT_OK;
}

void rift_wal_close(rift_wal *wal)
{
    if (wal == NULL) return;
    if (wal->opened != 0u && wal->stream != NULL) {
        (void)fflush((FILE *)wal->stream);
        (void)fclose((FILE *)wal->stream);
    }
    memset(wal, 0, sizeof(*wal));
}

