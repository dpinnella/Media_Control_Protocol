#include "Packet.h"
#include <stdint.h>
#include <vector>

class PacketParser{
public:
    bool feed(uint8_t byte, Packet &packet);

private:
    enum State {
        WAIT_START,
        READ_HEADER,
        READ_PAYLOAD,
        READ_CRC
    } state = WAIT_START;

    void checkHeader(Packet &packet);

    uint8_t *buff = new uint8_t[64];
    size_t counter = 0; 
    size_t payloadLength = 0;
};