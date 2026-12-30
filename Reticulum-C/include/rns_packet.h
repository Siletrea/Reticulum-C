
#ifndef RNS_PACKET_H
#define RNS_PACKET_H

#include <stddef.h>
#include <stdint.h>

#define RNS_MTU          500
#define RNS_HASH_SIZE    16
#define RNS_PACKET_DATA  481

#define RNS_HEADER_1     0
#define RNS_HEADER_2     1

#define RNS_DEST_SINGLE  0
#define RNS_DEST_GROUP   1
#define RNS_DEST_PLAIN   2
#define RNS_DEST_LINK    3

#define RNS_PACKET_DATA_TYPE 0
#define RNS_PACKET_ANNOUNCE  1
#define RNS_PACKET_LINKREQ   2
#define RNS_PACKET_PROOF     3

typedef struct {
    uint8_t header_type;
    uint8_t context_flag;
    uint8_t transport_type;
    uint8_t destination_type;
    uint8_t packet_type;
    uint8_t hops;

    uint8_t address_1[16];
    uint8_t address_2[16];

    uint8_t context;
    uint8_t data[RNS_PACKET_DATA];
    size_t data_len;
} RnsPacket;

int rns_packet_encode(
    const RnsPacket *packet,
    uint8_t *output,
    size_t capacity,
    size_t *output_len
);

int rns_packet_decode(
    const uint8_t *input,
    size_t input_len,
    RnsPacket *packet
);

#endif
