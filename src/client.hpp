#pragma once

#include <string>
#include <utility>
#include <vector>

using Packet = std::pair<std::string, std::string>; // packet data, destination client ID

class Client {
private:
    std::string clientId;
    std::vector<std::string> receivedPackets;

public:
    Client(std::string id) {
        clientId = id;
    }

    void receivePacket(Packet packet) {
        if (packet.second == clientId) {
            receivedPackets.push_back(packet.first);
        }
    }
    std::string getClientId() {
        return clientId;
    }
    std::vector<std::string> getReceivedPackets() {
        return receivedPackets;
    }
};
