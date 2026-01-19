#include "Packet.h"

class PacketRouter {
public:
    virtual void handlePacket(const Packet& p) = 0;
};