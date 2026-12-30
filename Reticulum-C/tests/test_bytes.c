#include "rns_bytes.h"
#include <assert.h>

int main(void)
{
    uint8_t data[8];
    uint16_t a;
    uint32_t b;

    RnsWriter w;
    RnsReader r;

    rns_writer_init(&w, data, sizeof(data));

    assert(rns_write_be16(&w, 0x1234));
    assert(rns_write_be32(&w, 0x56789abc));

    rns_reader_init(&r, data, w.len);

    assert(rns_read_be16(&r, &a));
    assert(rns_read_be32(&r, &b));

    assert(a == 0x1234);
    assert(b == 0x56789abc);

    assert(!rns_read_u8(&r, data));

    return 0;
}