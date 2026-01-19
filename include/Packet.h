#include <cstdint>
#include <vector>

#define MIN_PACKET_SIZE 6

class Packet{
    public:
    uint8_t start = 0x02;
    uint8_t addr;
    uint8_t type;
    uint8_t length;
    std::vector<uint8_t> payload;
    uint16_t checksum = 0xAA;

    Packet(uint8_t addr, uint8_t type, uint8_t length, const std::vector<uint8_t>& payload){
        this->addr = addr;
        this->type = type;
        this->length = length;
        this->payload = payload;
        //this->checksum = calculateChecksum();
    }

    static bool decode(uint8_t* buff, size_t len, Packet &packet);
    static bool encode(uint8_t* buff, size_t &len, Packet &packet);

    uint8_t computeChecksum(uint8_t* buff, size_t buffLen);
    bool verifyChecksum() const;

    
};