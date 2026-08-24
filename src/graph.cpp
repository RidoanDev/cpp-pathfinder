#include "graph.hpp"

#include <queue>
#include <limits>
#include <algorithm>

void Graph::addNode(int id) {
    adjacency_.emplace(id, std::vector<Edge>{});
}

void Graph::addEdge(int from, int to, double weight, bool bidirectional) {
    addNode(from);
    addNode(to);
    adjacency_[from].push_back({to, weight});
    if (bidirectional) {
        adjacency_[to].push_back({from, weight});
    }
}

std::optional<std::pair<double, std::vector<int>>> Graph::shortestPath(int start, int goal) const {
    if (adjacency_.find(start) == adjacency_.end() || adjacency_.find(goal) == adjacency_.end()) {
        return std::nullopt;
    }

    std::unordered_map<int, double> dist;
    std::unordered_map<int, int> prev;
    for (const auto& [node, _] : adjacency_) {
        dist[node] = std::numeric_limits<double>::infinity();
    }
    dist[start] = 0.0;

    using QueueItem = std::pair<double, int>; // (distance, node)
    std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<>> pq;
    pq.push({0.0, start});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if (d > dist[node]) continue;
        if (node == goal) break;

        auto it = adjacency_.find(node);
        if (it == adjacency_.end()) continue;

        for (const Edge& edge : it->second) {
            double newDist = d + edge.weight;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                prev[edge.to] = node;
                pq.push({newDist, edge.to});
            }
        }
    }

    if (dist[goal] == std::numeric_limits<double>::infinity()) {
        return std::nullopt;
    }

    std::vector<int> path;
    int current = goal;
    path.push_back(current);
    while (current != start) {
        current = prev[current];
        path.push_back(current);
    }
    std::reverse(path.begin(), path.end());

    return std::make_pair(dist[goal], path);
}
