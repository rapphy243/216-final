#pragma once

#include "graph.hpp"
#include "router.hpp"

#include <string>
#include <unordered_map>

class Network {
private:
    Graph graph;
    std::unordered_map<std::string, Router> routers;
    std::unordered_map<std::string, std::string> clientRouters;

public:
    void addRouter(std::string routerId) {
        if (routers.count(routerId) > 0) { // router already exists
            return;
        }

        graph.addNode(routerId);
        routers.emplace(routerId, Router(routerId));
    }

    bool connectRouters(std::string firstRouter, std::string secondRouter, int weight) {
        if (routers.count(firstRouter) == 0 || routers.count(secondRouter) == 0 || weight < 0) { // one or both routers don't exist, or weight is negative
            return false;
        }

        graph.addUndirectedEdge(firstRouter, secondRouter, weight);
        return true;
    }

    void addClient(std::string routerId, Client client) {
        if (routers.count(routerId) == 0) { // router doesn't exist
            return;
        }

        std::string clientId = client.getClientId();

        if (clientRouters.count(clientId) > 0) { // client already exists in the network
            return;
        }

        routers.at(routerId).addClient(client);
        clientRouters.emplace(clientId, routerId);
    }

    bool sendPacket(std::string sourceRouter, Packet packet) {
        if (routers.count(sourceRouter) == 0 ||  clientRouters.count(packet.second) == 0) { // source router or destination client doesn't exist
            return false;
        }

        std::string destinationRouter = clientRouters.at(packet.second);

        if (dijkstra(graph, sourceRouter, destinationRouter) == -1) { // no path exists between source router and destination router
            return false;
        }

        return routers.at(destinationRouter).sendPacket(packet);
    }

    Router &getRouter(std::string routerId) {
        return routers.at(routerId);
    }

    std::unordered_map<std::string, Router>& getRouters() {
        return routers;
    }

    std::unordered_map<std::string, std::string>& getClientRouters() {
        return clientRouters;
    }
};
