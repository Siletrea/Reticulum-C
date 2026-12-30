#include "rns_bytes.h"

void rns_reader_init(RnsReader *r, const uint8_t *p, size_t n)
{
    r->data = p;
    r->len = n;
    r->pos = 0;
}

void rns_writer_init(RnsWriter *w, uint8_t *p, size_t n)
{
    w->data = p;
    w->cap = n;
    w->len = 0;
}

bool rns_read_bytes(RnsReader *r, uint8_t *out, size_t n)
{
    if (!r || !out || r->pos > r->len || n > r->len - r->pos)
        return false;

    for (size_t i = 0; i < n; i++)
        out[i] = r->data[r->pos++];

    return true;
}

bool rns_read_u8(RnsReader *r, uint8_t *v)
{
    return rns_read_bytes(r, v, 1);
}

bool rns_read_be16(RnsReader *r, uint16_t *v)
{
    uint8_t b[2];

    if (!v || !rns_read_bytes(r, b, 2))
        return false;

    *v = ((uint16_t)b[0] << 8) | b[1];
    return true;
}

bool rns_read_be32(RnsReader *r, uint32_t *v)
{
    uint8_t b[4];

    if (!v || !rns_read_bytes(r, b, 4))
        return false;

    *v = ((uint32_t)b[0] << 24) |
         ((uint32_t)b[1] << 16) |
         ((uint32_t)b[2] << 8) | b[3];

    return true;
}

bool rns_write_bytes(RnsWriter *w, const uint8_t *p, size_t n)
{
    if (!w || (!p && n) || w->len > w->cap || n > w->cap - w->len)
        return false;

    for (size_t i = 0; i < n; i++)
        w->data[w->len++] = p[i];

    return true;
}

bool rns_write_u8(RnsWriter *w, uint8_t v)
{
    return rns_write_bytes(w, &v, 1);
}

bool rns_write_be16(RnsWriter *w, uint16_t v)
{
    uint8_t b[] = {v >> 8, v & 0xff};
    return rns_write_bytes(w, b, 2);
}

bool rns_write_be32(RnsWriter *w, uint32_t v)
{
    uint8_t b[] = {
        v >> 24, v >> 16, v >> 8, v
    };

    return rns_write_bytes(w, b, 4);
}