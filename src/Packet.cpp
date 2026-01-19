#include <stdexcept>

#include "Packet.h"




bool Packet::decode(uint8_t* buff, size_t len, Packet &packet){
    // If packet is too short, buff does not contain a proper packet.
    if(len < MIN_PACKET_SIZE) return false;

    // Catches incorrect payload capturing. 
    uint8_t payloadLen = buff[3];
    if(len != payloadLen + 5) return false;

    // Verifies checksum 
    uint8_t crc = packet.computeChecksum(buff, len - 1);
    if (crc != buff[len - 1]) return false;

    // Defines packet address, type, and payload length.
    packet.addr = buff[1];
    packet.type = buff[2];
    packet.length = buff[3];

    for(int i = 0; i < packet.length; i++){
        packet.payload.push_back(buff[i+4]);
    }
    packet.checksum = buff[len-1];

    return true;

}

bool Packet::encode(uint8_t* buff, size_t &len, Packet &packet){
    size_t counter = 0;

    buff[counter++] = packet.start;
    buff[counter++] = packet.addr;
    buff[counter++] = packet.type;
    buff[counter++] = packet.length;

    for(uint8_t p : packet.payload){
        buff[counter++] = p;
    }

    buff[counter++] = packet.checksum;
    
    len = counter;

    return true;
    
}


uint8_t  Packet::computeChecksum(uint8_t* buff, size_t len){
    uint8_t checksum = 0;
    for(size_t i = 0; i < len; i++ ){
        checksum += buff[i];
    }
    return checksum;
}

bool Packet::verifyChecksum() const{
    return true;
}