#include <iostream>
#include "Graph.h"

using namespace std;

int main() {

    Graph<char> graph(true, true);

    graph.add_vertex('A');
    graph.add_vertex('B');
    graph.add_vertex('C');
    graph.add_vertex('D');
    graph.add_vertex('E');
    graph.add_vertex('F');

    graph.add_edge('A', 'B', 2);
    graph.add_edge('A', 'C', 4);
    graph.add_edge('B', 'C', 1);
    graph.add_edge('B', 'D', 4);
    graph.add_edge('B', 'E', 2);
    graph.add_edge('C', 'E', 3);
    graph.add_edge('D', 'F', 2);
    graph.add_edge('E', 'D', 3);
    graph.add_edge('E', 'F', 2);

    graph.print();
    cout << endl;

    cout << "BFS: ";
    for (char c : graph.breadth_first_search('A')) {
        cout << c << ", ";
    }
    cout << endl;

    cout << "\nDFS: ";
    for (char c : graph.depth_first_search('A')) {
        cout << c << ", ";
    }
    cout << endl;

    cout << "\nShortest Path: " << endl;
    unordered_map<char, char> parent;
    // unordered_map<char, int> cost = graph.shortest_path('A', previous);
    for (auto& [vertex, cost] : graph.dijkstra_shortest_path('A', parent)) {
        cout << vertex << "[" << cost << "], parent: " << parent[vertex] << endl;
    }

    return 0;
}
