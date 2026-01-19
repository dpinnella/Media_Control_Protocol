#include "PacketParser.h"

#define START_BYTE 0x02
#define MAX_PAYLOAD 32

bool PacketParser::feed(uint8_t byte, Packet& packet) {
    switch (state) {

    case WAIT_START:
        if (byte == START_BYTE) {
            counter = 0;
            buff[counter++] = byte;
            state = READ_HEADER;
        }
        return false;

    case READ_HEADER:
        buff[counter++] = byte;

        if (counter == 4) { // START + ADDR + TYPE + LEN
            payloadLength = buff[3];

            if (payloadLength > MAX_PAYLOAD) {
                state = WAIT_START;
                return false;
            }

            state = READ_PAYLOAD;
        }
        return false;

    case READ_PAYLOAD:
        buff[counter++] = byte;

        if (counter == 4 + payloadLength) {
            state = READ_CRC;
        }
        return false;

    case READ_CRC:
        buff[counter++] = byte;

        state = WAIT_START;

        // Validate and decode
        return Packet::decode(buff, counter, packet);
    }

    return false;
}


