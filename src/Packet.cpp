#include <stdexcept>

#include "Packet.h"


std::vector<uint8_t> Packet::toBytes() const {
    std::vector<uint8_t> data;
    data.push_back(start);
    data.push_back(addr);
    data.push_back(type);
    data.push_back(length);
    data.insert(data.end(), payload.begin(), payload.end());
    uint16_t cs = calculateChecksum();
    data.push_back(static_cast<uint8_t>(cs >> 8)); // High byte
    data.push_back(static_cast<uint8_t>(cs & 0xFF)); // Low byte
    return data;
}

Packet Packet::fromBytes(const std::vector<uint8_t>& data) {
    if (data.size() < 6 || data[0] != 0x02) {
        throw std::invalid_argument("Invalid packet data");
    }
    uint8_t addr = data[1];
    uint8_t type = data[2];
    uint8_t length = data[3];
    std::vector<uint8_t> payload(data.begin() + 4, data.begin() + 4 + length);
    Packet packet(addr, type, length, payload);
    packet.checksum = (static_cast<uint16_t>(data[data.size() - 2]) << 8) | data[data.size() - 1];
    return packet;
}

uint16_t  Packet::calculateChecksum() const{

}

bool Packet::verifyChecksum() const{
    return true;
}