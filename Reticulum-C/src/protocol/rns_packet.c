
#include "rns_packet.h"
#include <string.h>

/* Reticulum packet flag masks. */
#define FLAG_IFAC      0x80
#define FLAG_HEADER_2  0x40
#define FLAG_CONTEXT   0x20
#define FLAG_TRANSPORT 0x10

/* Return the fixed header size. */
static size_t header_size(uint8_t type)
{
    switch (type) {
        case RNS_HEADER_1: return 19;
        case RNS_HEADER_2: return 35;
        default: return 0;
    }
}

/* Encode a packet into its wire representation. */
int rns_packet_encode(
    const RnsPacket *p,
    uint8_t *out,
    size_t capacity,
    size_t *out_len)
{
    size_t header, total;
    uint8_t flags;

    if (!p || !out || !out_len)
        return -1;

    *out_len = 0;

    if (p->destination_type > RNS_DEST_LINK ||
        p->packet_type > RNS_PACKET_PROOF ||
        p->context_flag > 1 ||
        p->transport_type > 1)
        return -1;

    header = header_size(p->header_type);

    if (!header || p->data_len > sizeof(p->data))
        return -1;

    total = header + p->data_len;

    if (total > RNS_MTU || capacity < total)
        return -1;

    flags = (p->header_type == RNS_HEADER_2 ? FLAG_HEADER_2 : 0) |
            (p->context_flag ? FLAG_CONTEXT : 0) |
            (p->transport_type ? FLAG_TRANSPORT : 0) |
            (p->destination_type << 2) |
            p->packet_type;

    out[0] = flags;
    out[1] = p->hops;

    memcpy(out + 2, p->address_1, RNS_HASH_SIZE);

    if (p->header_type == RNS_HEADER_2)
        memcpy(out + 18, p->address_2, RNS_HASH_SIZE);

    out[header - 1] = p->context;

    if (p->data_len)
        memcpy(out + header, p->data, p->data_len);

    *out_len = total;
    return 0;
}

/* Decode a wire packet into an RnsPacket. */
int rns_packet_decode(
    const uint8_t *in,
    size_t input_len,
    RnsPacket *p)
{
    size_t header;
    uint8_t flags;

    if (!in || !p || input_len < 19 || input_len > RNS_MTU)
        return -1;

    flags = in[0];

    /* IFAC packets require separate authentication handling. */
    if (flags & FLAG_IFAC)
        return -2;

    memset(p, 0, sizeof(*p));

    p->header_type = (flags & FLAG_HEADER_2) ?
                     RNS_HEADER_2 : RNS_HEADER_1;

    header = header_size(p->header_type);

    if (input_len < header)
        return -1;

    p->context_flag = !!(flags & FLAG_CONTEXT);
    p->transport_type = !!(flags & FLAG_TRANSPORT);
    p->destination_type = (flags >> 2) & 3;
    p->packet_type = flags & 3;
    p->hops = in[1];

    memcpy(p->address_1, in + 2, RNS_HASH_SIZE);

    if (p->header_type == RNS_HEADER_2)
        memcpy(p->address_2, in + 18, RNS_HASH_SIZE);

    p->context = in[header - 1];
    p->data_len = input_len - header;

    if (p->data_len > sizeof(p->data))
        return -1;

    if (p->data_len)
        memcpy(p->data, in + header, p->data_len);

    return 0;
}

