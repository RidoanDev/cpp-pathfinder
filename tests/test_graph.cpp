#include <cassert>
#include <iostream>
#include "graph.hpp"

void testSimplePath() {
    Graph g;
    g.addEdge(1, 2, 4.0);
    g.addEdge(1, 3, 1.0);
    g.addEdge(3, 2, 1.0);
    g.addEdge(2, 4, 1.0);
    g.addEdge(3, 4, 5.0);

    auto result = g.shortestPath(1, 4);
    assert(result.has_value());
    auto [distance, path] = *result;
    assert(distance == 3.0); // 1 -> 3 -> 2 -> 4
    assert(path.size() == 4);
    std::cout << "testSimplePath passed\n";
}

void testUnreachableNode() {
    Graph g;
    g.addEdge(1, 2, 1.0);
    g.addNode(99);

    auto result = g.shortestPath(1, 99);
    assert(!result.has_value());
    std::cout << "testUnreachableNode passed\n";
}

void testSameStartAndGoal() {
    Graph g;
    g.addEdge(1, 2, 1.0);

    auto result = g.shortestPath(1, 1);
    assert(result.has_value());
    assert(result->first == 0.0);
    std::cout << "testSameStartAndGoal passed\n";
}

int main() {
    testSimplePath();
    testUnreachableNode();
    testSameStartAndGoal();
    std::cout << "All tests passed.\n";
    return 0;
}
