#pragma once

#include <vector>
#include <unordered_map>
#include <optional>
#include <string>

struct Edge {
    int to;
    double weight;
};

class Graph {
public:
    void addNode(int id);
    void addEdge(int from, int to, double weight, bool bidirectional = true);

    // Dijkstra's shortest path. Returns distance and the path, or nullopt if unreachable.
    std::optional<std::pair<double, std::vector<int>>> shortestPath(int start, int goal) const;

    size_t nodeCount() const { return adjacency_.size(); }

private:
    std::unordered_map<int, std::vector<Edge>> adjacency_;
};
