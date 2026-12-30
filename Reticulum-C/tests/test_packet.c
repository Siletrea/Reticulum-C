
#include "rns_packet.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    RnsPacket sent = {0}, received = {0};
    uint8_t wire[RNS_MTU];
    size_t wire_len = 0;

    sent.header_type = RNS_HEADER_1;
    sent.context_flag = 1;
    sent.transport_type = 0;
    sent.destination_type = RNS_DEST_SINGLE;
    sent.packet_type = RNS_PACKET_DATA_TYPE;
    sent.hops = 3;
    sent.context = 0;

    memcpy(sent.data, "hello", 5);
    sent.data_len = 5;

    assert(rns_packet_encode(
        &sent, wire, sizeof(wire), &wire_len
    ) == 0);

    assert(wire_len == 24);

    assert(rns_packet_decode(
        wire, wire_len, &received
    ) == 0);

    assert(received.hops == 3);
    assert(received.data_len == 5);
    assert(memcmp(received.data, "hello", 5) == 0);

    /* Test the maximum Header 2 packet size. */
    memset(&sent, 0, sizeof(sent));

    sent.header_type = RNS_HEADER_2;
    sent.destination_type = RNS_DEST_SINGLE;
    sent.packet_type = RNS_PACKET_DATA_TYPE;
    sent.data_len = 465;

    assert(rns_packet_encode(
        &sent, wire, sizeof(wire), &wire_len
    ) == 0);

    assert(wire_len == RNS_MTU);

    assert(rns_packet_decode(
        wire, wire_len, &received
    ) == 0);

    assert(received.data_len == 465);

    return 0;
}
