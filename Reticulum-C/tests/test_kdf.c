#include "rns_kdf.h"
#include <assert.h>
#include <stdint.h>
#include <string.h>

static int matches(const uint8_t *data, const char *hex, size_t len)
{
    static const char digits[] = "0123456789abcdef";

    for (size_t i = 0; i < len; i++)
        if (digits[data[i] >> 4] != hex[i*2] ||
            digits[data[i] & 15] != hex[i*2+1])
            return 0;

    return 1;
}

int main(void)
{
    uint8_t key[20], output[42];
    uint8_t ikm[22], salt[13], info[10];

    memset(key, 0x0b, sizeof(key));

    rns_hmac_sha256(
        key, sizeof(key),
        (const uint8_t *)"Hi There", 8,
        output
    );

    assert(matches(output,
        "b0344c61d8db38535ca8afceaf0bf12b"
        "881dc200c9833da726e9376c2e32cff7", 32));

    memset(ikm, 0x0b, sizeof(ikm));

    for (size_t i = 0; i < sizeof(salt); i++)
        salt[i] = (uint8_t)i;

    for (size_t i = 0; i < sizeof(info); i++)
        info[i] = (uint8_t)(0xf0+i);

    assert(rns_hkdf_sha256(
        ikm, sizeof(ikm),
        salt, sizeof(salt),
        info, sizeof(info),
        output, sizeof(output)
    ) == 0);

    assert(matches(output,
        "3cb25f25faacd57a90434f64d0362f2a"
        "2d2d0a90cf1a5a4c5db02d56ecc4c5bf"
        "34007208d5b887185865", 42));

    return 0;
}