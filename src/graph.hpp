#include <functional>
#include <queue>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using Edge = std::pair<std::string, int>;
using AdjacencyMap = std::unordered_map<std::string, std::vector<Edge>>;

class Graph {
private:
    AdjacencyMap adjacencyMap;

public:
    void addNode(const std::string &node) {
        adjacencyMap.try_emplace(node);
    }

    void addEdge(const std::string &from, const std::string &to, int weight) {
        addNode(from);
        addNode(to);
        adjacencyMap[from].push_back({to, weight});
    }

    void addUndirectedEdge(const std::string &from, const std::string &to, int weight) {
        addEdge(from, to, weight);
        if (from != to) {
            addEdge(to, from, weight);
        }
    }

    const AdjacencyMap &getAdjacencyMap() const {
        return adjacencyMap;
    }
};

int dijkstra(Graph &graph, const std::string &source, const std::string &destination) {
    const AdjacencyMap &adj = graph.getAdjacencyMap();

    // make sure both nodes are in the graph
    if (adj.count(source) == 0 || adj.count(destination) == 0) {
        return -1;
    }

    // dijkstra doesn't work with negative weights
    for (const auto &entry : adj) {
        for (const Edge &edge : entry.second) {
            if (edge.second < 0) {
                return -1;
            }
        }
    }

    std::priority_queue<std::pair<int, std::string>, std::vector<std::pair<int, std::string>>, std::greater<std::pair<int, std::string>>> pq;
    std::unordered_map<std::string, int> dist;
    std::unordered_set<std::string> visited;

    // Source has a "0" weight
    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        std::string node = pq.top().second;
        pq.pop();

        // skip nodes we already looked at
        if (visited.count(node) > 0) {
            continue;
        }
        visited.insert(node);

        if (node == destination) {
            return d;
        }

        for (const Edge &edge : adj.at(node)) {
            std::string next = edge.first;
            int weight = edge.second;

            
            if (d > std::numeric_limits<int>::max() - weight) {
                continue;
            }

            int newDist = d + weight;
            if (dist.count(next) == 0 || newDist < dist[next]) {
                dist[next] = newDist;
                pq.push({newDist, next});
            }
        }
    }

    return -1; // no path found
}
