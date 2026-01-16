#include <cstdint>
#include <vector>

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


    std::vector<uint8_t> toBytes() const;

    static Packet fromBytes(const std::vector<uint8_t>& data);

    uint16_t calculateChecksum() const;
    bool verifyChecksum() const;

};