#include <random>
#include <iostream>
#include "src/network.hpp"

short randomWeight() {
    return static_cast<short>((std::rand() % 10) + 1);
}

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    Network network;

    network.addRouter("R1");
    network.addRouter("R2");
    network.addRouter("R3");

    network.connectRouters("R1", "R2", 1);

    network.addClient("R1", Client("C1"));
    network.addClient("R2", Client("C2"));
    network.addClient("R3", Client("C3"));

    if (network.sendPacket("R1", {"Hello C2", "C2"})) {
        std::cout << "Packet sent to C2\n";
    }
    else {
        std::cout << "Could not send packet to C2\n";
    }

    if (network.sendPacket("R1", {"Hello C3", "C3"})) {
        std::cout << "Packet sent to C3\n";
    }
    else {
        std::cout << "Could not send packet to C3\n";
    }

    Network biggerNetwork;

    for (int i = 1; i <= 6; i++) {
        biggerNetwork.addRouter("R" + to_string(i));
    }

    short weight12 = randomWeight();
    short weight13 = randomWeight();
    short weight23 = randomWeight();
    short weight24 = randomWeight();
    short weight35 = randomWeight();
    short weight46 = randomWeight();
    short weight56 = randomWeight();

    biggerNetwork.connectRouters("R1", "R2", weight12);
    biggerNetwork.connectRouters("R1", "R3", weight13);
    biggerNetwork.connectRouters("R2", "R3", weight23);
    biggerNetwork.connectRouters("R2", "R4", weight24);
    biggerNetwork.connectRouters("R3", "R5", weight35);
    biggerNetwork.connectRouters("R4", "R6", weight46);
    biggerNetwork.connectRouters("R5", "R6", weight56);

    biggerNetwork.addClient("R1", Client("C1"));
    biggerNetwork.addClient("R3", Client("C3"));
    biggerNetwork.addClient("R5", Client("C5"));
    biggerNetwork.addClient("R6", Client("C6"));

    cout << "\nBigger network links:\n";
    cout << "R1 -- R2 (weight " << weight12 << ")\n";
    cout << "R1 -- R3 (weight " << weight13 << ")\n";
    cout << "R2 -- R3 (weight " << weight23 << ")\n";
    cout << "R2 -- R4 (weight " << weight24 << ")\n";
    cout << "R3 -- R5 (weight " << weight35 << ")\n";
    cout << "R4 -- R6 (weight " << weight46 << ")\n";
    cout << "R5 -- R6 (weight " << weight56 << ")\n";

    cout << "\nClients:\n";
    cout << "R1: C1\n";
    cout << "R3: C3\n";
    cout << "R5: C5\n";
    cout << "R6: C6\n";

    cout << "\nPacket tests:\n";
    cout << "R1 -> C6: "
         << (biggerNetwork.sendPacket("R1", {"Hello C6", "C6"}) ? "sent" : "failed")
         << '\n';

    cout << "R3 -> C5: "
         << (biggerNetwork.sendPacket("R3", {"Hello C5", "C5"}) ? "sent" : "failed")
         << '\n';

    cout << "R6 -> C1: "
         << (biggerNetwork.sendPacket("R6", {"Hello C1", "C1"}) ? "sent" : "failed")
         << '\n';

    cout << "R1 -> C9: "
         << (biggerNetwork.sendPacket("R1", {"Hello C9", "C9"}) ? "sent" : "failed")
         << '\n';

    cout << "R9 -> C6: "
         << (biggerNetwork.sendPacket("R9", {"Hello C6", "C6"}) ? "sent" : "failed")
         << '\n';

        
    for (int i = 1; i <= 6; i++) {
        std::string routerId = "R" + std::to_string(i);
        Router &router = biggerNetwork.getRouter(routerId);

        std::cout << "\nRouter " << routerId << ":\n";
        for (auto &[clientId, client] : router.getClients()) {
            std::cout << "Client " << clientId << " received packets:\n";
            for (auto &packet : client.getReceivedPackets()) {
                std::cout << "- " << packet << '\n';
            }
        }
    }

    Network randomNetwork;
    int randomRouterCount = (rand() % 5) + 4; // 4 to 8 routers
    vector<vector<bool>> linkExists(randomRouterCount + 1, vector<bool>(randomRouterCount + 1, false));

    for (int i = 1; i <= randomRouterCount; i++) {
        randomNetwork.addRouter("R" + to_string(i));
    }

    cout << "\nRandom network links:\n";

    auto addRandomLink = [&](int first, int second) {
        short weight = randomWeight();
        randomNetwork.connectRouters(
            "R" + to_string(first),
            "R" + to_string(second),
            weight
        );
        linkExists[first][second] = true;
        linkExists[second][first] = true;

        cout << "R" << first << " -- R" << second
             << " (weight " << weight << ")\n";
    };

    // Random links that keep every router connected.
    for (int i = 2; i <= randomRouterCount; i++) {
        int parent = (rand() % (i - 1)) + 1;
        addRandomLink(parent, i);
    }

    // Add more links randomly
    for (int i = 1; i <= randomRouterCount; i++) {
        for (int j = i + 1; j <= randomRouterCount; j++) {
            if (!linkExists[i][j] && rand() % 2 == 0) {
                addRandomLink(i, j);
            }
        }
    }

    // Add a client to every router so any router can be a packet destination.
    for (int i = 1; i <= randomRouterCount; i++) {
        randomNetwork.addClient(
            "R" + to_string(i),
            Client("RC" + to_string(i))
        );
    }

    cout << "\nRandom network packet tests:\n";

    for (int test = 1; test <= 3; test++) {
        int sourceRouter = (rand() % randomRouterCount) + 1;
        int destinationRouter = (rand() % randomRouterCount) + 1;

        while (destinationRouter == sourceRouter) {
            destinationRouter = (rand() % randomRouterCount) + 1;
        }

        string sourceId = "R" + to_string(sourceRouter);
        string clientId = "RC" + to_string(destinationRouter);
        string message = "Random test packet " + to_string(test);

        bool sent = randomNetwork.sendPacket(sourceId, {message, clientId});

        cout << sourceId << " -> " << clientId << ": "
             << (sent ? "sent" : "failed") << '\n';
    }

    cout << "Unknown client: "
         << (randomNetwork.sendPacket("R1", {"Test", "C999"}) ? "sent" : "failed")
         << '\n';

    cout << "Unknown source: "
         << (randomNetwork.sendPacket("R999", {"Test", "RC1"}) ? "sent" : "failed")
         << '\n';
}
