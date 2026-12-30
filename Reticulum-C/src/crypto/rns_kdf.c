#include "rns_kdf.h"
#include "rns_sha256.h"
#include <string.h>

#define HASH_LEN 32
#define BLOCK_LEN 64
#define MAX_OUTPUT (255 * HASH_LEN)

static void hmac_parts(
    const uint8_t *key, size_t key_len,
    const uint8_t *a, size_t a_len,
    const uint8_t *b, size_t b_len,
    const uint8_t *d, size_t d_len,
    uint8_t out[32])
{
    uint8_t k[BLOCK_LEN] = {0};
    uint8_t inner[HASH_LEN];
    uint8_t pad[BLOCK_LEN];
    RnsSha256 ctx;

    if (key_len > BLOCK_LEN)
        rns_sha256(key, key_len, k);
    else if (key_len)
        memcpy(k, key, key_len);

    for (size_t i = 0; i < BLOCK_LEN; i++)
        pad[i] = k[i] ^ 0x36;

    rns_sha256_init(&ctx);
    rns_sha256_update(&ctx, pad, BLOCK_LEN);
    rns_sha256_update(&ctx, a, a_len);
    rns_sha256_update(&ctx, b, b_len);
    rns_sha256_update(&ctx, d, d_len);
    rns_sha256_final(&ctx, inner);

    for (size_t i = 0; i < BLOCK_LEN; i++)
        pad[i] = k[i] ^ 0x5c;

    rns_sha256_init(&ctx);
    rns_sha256_update(&ctx, pad, BLOCK_LEN);
    rns_sha256_update(&ctx, inner, HASH_LEN);
    rns_sha256_final(&ctx, out);

    memset(k, 0, sizeof(k));
    memset(inner, 0, sizeof(inner));
    memset(pad, 0, sizeof(pad));
}

void rns_hmac_sha256(
    const uint8_t *key, size_t key_len,
    const uint8_t *data, size_t data_len,
    uint8_t out[32])
{
    if (!out || (!key && key_len) || (!data && data_len))
        return;

    hmac_parts(key, key_len, data, data_len, NULL, 0, NULL, 0, out);
}

int rns_hkdf_sha256(
    const uint8_t *ikm, size_t ikm_len,
    const uint8_t *salt, size_t salt_len,
    const uint8_t *info, size_t info_len,
    uint8_t *out, size_t out_len)
{
    uint8_t prk[HASH_LEN], t[HASH_LEN], zero[HASH_LEN] = {0};
    uint8_t counter = 1;
    size_t done = 0, t_len = 0;

    if ((!ikm && ikm_len) || (!salt && salt_len) ||
        (!info && info_len) || (!out && out_len) ||
        out_len > MAX_OUTPUT)
        return -1;

    if (!salt || !salt_len) {
        salt = zero;
        salt_len = HASH_LEN;
    }

    rns_hmac_sha256(salt, salt_len, ikm, ikm_len, prk);

    while (done < out_len) {
        hmac_parts(prk, HASH_LEN,
                   t, t_len,
                   info, info_len,
                   &counter, 1, t);

        t_len = HASH_LEN;

        size_t n = out_len - done;
        if (n > HASH_LEN)
            n = HASH_LEN;

        memcpy(out + done, t, n);
        done += n;
        counter++;
    }

    memset(prk, 0, sizeof(prk));
    memset(t, 0, sizeof(t));
    memset(zero, 0, sizeof(zero));

    return 0;
}