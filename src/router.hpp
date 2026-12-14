#pragma once

#include "client.hpp"

#include <string>
#include <unordered_map>
#include <utility>

class Router {
private:
    std::string routerId;
    std::unordered_map<std::string, Client> clients;

public:
    Router(std::string id) {
        routerId = id;
    }

    std::string getRouterId() {
        return routerId;
    }

    void addClient(Client client) {
        std::string id = client.getClientId();
        clients.emplace(id, client);
    }

    std::unordered_map<std::string, Client>& getClients() {
        return clients;
    }

    bool sendPacket(Packet packet) {
        if (clients.count(packet.second) == 0) {
            return false;
        }

        clients.at(packet.second).receivePacket(packet);
        return true;
    }

    Client &getClient(std::string id) {
        return clients.at(id);
    }
};
