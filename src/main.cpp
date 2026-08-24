#include <iostream>
#include "graph.hpp"

int main() {
    Graph g;
    g.addEdge(1, 2, 4.0);
    g.addEdge(1, 3, 1.0);
    g.addEdge(3, 2, 1.0);
    g.addEdge(2, 4, 1.0);
    g.addEdge(3, 4, 5.0);

    auto result = g.shortestPath(1, 4);
    if (result) {
        auto [distance, path] = *result;
        std::cout << "Shortest distance: " << distance << "\n";
        std::cout << "Path: ";
        for (size_t i = 0; i < path.size(); ++i) {
            std::cout << path[i];
            if (i + 1 < path.size()) std::cout << " -> ";
        }
        std::cout << "\n";
    } else {
        std::cout << "No path found.\n";
    }

    return 0;
}
