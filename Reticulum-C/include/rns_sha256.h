#ifndef RNS_SHA256_H
#define RNS_SHA256_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[8];
    uint64_t bits;
    uint8_t block[64];
    size_t used;
} RnsSha256;

void rns_sha256_init(RnsSha256 *ctx);
void rns_sha256_update(RnsSha256 *ctx, const void *data, size_t len);
void rns_sha256_final(RnsSha256 *ctx, uint8_t out[32]);

void rns_sha256(const void *data, size_t len, uint8_t out[32]);

#endif