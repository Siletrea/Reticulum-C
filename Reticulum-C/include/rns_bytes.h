#ifndef RNS_BYTES_H
#define RNS_BYTES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    const uint8_t *data;
    size_t len;
    size_t pos;
} RnsReader;

typedef struct {
    uint8_t *data;
    size_t cap;
    size_t len;
} RnsWriter;

void rns_reader_init(RnsReader *, const uint8_t *, size_t);
void rns_writer_init(RnsWriter *, uint8_t *, size_t);

bool rns_read_u8(RnsReader *, uint8_t *);
bool rns_read_be16(RnsReader *, uint16_t *);
bool rns_read_be32(RnsReader *, uint32_t *);
bool rns_read_bytes(RnsReader *, uint8_t *, size_t);

bool rns_write_u8(RnsWriter *, uint8_t);
bool rns_write_be16(RnsWriter *, uint16_t);
bool rns_write_be32(RnsWriter *, uint32_t);
bool rns_write_bytes(RnsWriter *, const uint8_t *, size_t);

#endif