#include "rns_sha256.h"
#include <string.h>

#define ROTR(x,n) (((x) >> (n)) | ((x) << (32-(n))))
#define CH(x,y,z) (((x)&(y)) ^ (~(x)&(z)))
#define MAJ(x,y,z) (((x)&(y)) ^ ((x)&(z)) ^ ((y)&(z)))
#define S0(x) (ROTR(x,2) ^ ROTR(x,13) ^ ROTR(x,22))
#define S1(x) (ROTR(x,6) ^ ROTR(x,11) ^ ROTR(x,25))
#define G0(x) (ROTR(x,7) ^ ROTR(x,18) ^ ((x)>>3))
#define G1(x) (ROTR(x,17) ^ ROTR(x,19) ^ ((x)>>10))

static const uint32_t K[64] = {
    0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,
    0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
    0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,
    0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
    0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,
    0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
    0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,
    0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
    0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,
    0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
    0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,
    0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
    0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,
    0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
    0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,
    0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
};

static void transform(RnsSha256 *c, const uint8_t *p)
{
    uint32_t w[64], a,b,d,e,f,g,h,t1,t2,cc;

    for (int i = 0; i < 16; i++) {
        int j = i * 4;
        w[i] = ((uint32_t)p[j] << 24) |
               ((uint32_t)p[j+1] << 16) |
               ((uint32_t)p[j+2] << 8) | p[j+3];
    }

    for (int i = 16; i < 64; i++)
        w[i] = G1(w[i-2]) + w[i-7] + G0(w[i-15]) + w[i-16];

    a=c->h[0]; b=c->h[1]; cc=c->h[2]; d=c->h[3];
    e=c->h[4]; f=c->h[5]; g=c->h[6]; h=c->h[7];

    for (int i = 0; i < 64; i++) {
        t1 = h + S1(e) + CH(e,f,g) + K[i] + w[i];
        t2 = S0(a) + MAJ(a,b,cc);
        h=g; g=f; f=e; e=d+t1;
        d=cc; cc=b; b=a; a=t1+t2;
    }

    c->h[0]+=a; c->h[1]+=b; c->h[2]+=cc; c->h[3]+=d;
    c->h[4]+=e; c->h[5]+=f; c->h[6]+=g; c->h[7]+=h;
}

void rns_sha256_init(RnsSha256 *c)
{
    static const uint32_t iv[8] = {
        0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
        0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19
    };

    memcpy(c->h, iv, sizeof(iv));
    c->bits = 0;
    c->used = 0;
}

void rns_sha256_update(RnsSha256 *c, const void *data, size_t len)
{
    const uint8_t *p = data;

    if (!c || (!p && len))
        return;

    c->bits += (uint64_t)len * 8;

    while (len) {
        size_t n = 64 - c->used;
        if (n > len) n = len;

        memcpy(c->block + c->used, p, n);
        c->used += n;
        p += n;
        len -= n;

        if (c->used == 64) {
            transform(c, c->block);
            c->used = 0;
        }
    }
}

void rns_sha256_final(RnsSha256 *c, uint8_t out[32])
{
    uint64_t bits = c->bits;

    c->block[c->used++] = 0x80;

    if (c->used > 56) {
        memset(c->block + c->used, 0, 64 - c->used);
        transform(c, c->block);
        c->used = 0;
    }

    memset(c->block + c->used, 0, 56 - c->used);

    for (int i = 0; i < 8; i++)
        c->block[63-i] = (uint8_t)(bits >> (i*8));

    transform(c, c->block);

    for (int i = 0; i < 8; i++) {
        out[i*4]   = c->h[i] >> 24;
        out[i*4+1] = c->h[i] >> 16;
        out[i*4+2] = c->h[i] >> 8;
        out[i*4+3] = c->h[i];
    }

    memset(c, 0, sizeof(*c));
}

void rns_sha256(const void *data, size_t len, uint8_t out[32])
{
    RnsSha256 c;

    if (!out || (!data && len))
        return;

    rns_sha256_init(&c);
    rns_sha256_update(&c, data, len);
    rns_sha256_final(&c, out);
}