#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "src/graph.hpp"

using namespace std;

int main() {
    Graph graph;
    vector<pair<string, string>> edges = {
        {"1", "2"},
        {"2", "4"},
        {"4", "3"},
        {"1", "3"},
        {"3", "5"},
        {"1", "5"},
    };

    for (int i = 0; i < edges.size(); ++i) {
        graph.addEdge(edges[i].first, edges[i].second, 1);
    }

    vector<pair<string, string>> pairs = {
        {"1", "2"},
        {"1", "5"},
        {"2", "5"},
        {"5", "1"},
        {"2", "1"},
    };

    cout << "Starting Node\tEnding Node\tOutput\n";
    for (int i = 0; i < pairs.size(); ++i) {
        cout << pairs[i].first << '\t' << pairs[i].second << '\t' << dijkstra(graph, pairs[i].first, pairs[i].second) << '\n';
    }
}
