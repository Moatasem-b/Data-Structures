#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <unordered_set>
#include <list>
#include <queue>
#include <stack>
#include <vector>
#include <iostream>

template<class T>
struct Adjacent {
    T element;
    int weight;

    Adjacent(const T& element, int weight)
    :element(element), weight(weight) {}
};

template<class T>
class Graph {
private:
    std::unordered_map<T, std::list<Adjacent<T>>> adjacency_list;
    bool is_weighted, is_directed;

    bool add_edge_helper(const T& from, const T& to, int weight);
    bool remove_edge_helper(const T& from, const T& to);
    std::vector<T> breadth_first_search(const T& start, std::unordered_set<T>& visited);
    std::vector<T> depth_first_search(const T& start, std::unordered_set<T>& visited);

public:
    Graph(bool is_weighted, bool is_directed);
    void add_vertex(const T& element);
    bool add_edge(const T& u, const T& v, int weight = 1);
    bool remove_vertex(const T& element);
    bool remove_edge(const T& u, const T& v);
    bool has_edge(const T& u, const T& v);
    int get_weight(const T& u, const T& v);
    std::vector<T> breadth_first_search(const T& start);
    std::vector<T> full_breadth_first_search();
    std::vector<T> depth_first_search(const T& start);
    std::vector<T> full_depth_first_search();
    std::unordered_map<T, int> dijkstra_shortest_path(const T& start, std::unordered_map<T, T>& previous);
    void print();
};

template<class T>
Graph<T>::Graph(bool is_weighted, bool is_directed)
: is_weighted(is_weighted), is_directed(is_directed) {}

template<class T>
void Graph<T>::add_vertex(const T& element) {
    adjacency_list[element];
}

// if the edge exists, the weight will be updated
template<class T>
bool Graph<T>::add_edge(const T& u, const T& v, int weight) {
    weight = (is_weighted) ? weight : 1;
    bool is_added = add_edge_helper(u, v, weight);

    if (!is_directed) {
        add_edge_helper(v, u, weight);
    }

    return is_added;
}

template<class T>
bool Graph<T>::add_edge_helper(const T& from, const T& to, int weight) {
    auto& adjacents = adjacency_list[from];

    for (auto& adjacent : adjacents) {
        if (adjacent.element == to) {
            adjacent.weight = weight;
            return false;
        }
    }

    adjacents.push_back({to, weight});
    return true;
}

template<class T>
bool Graph<T>::remove_vertex(const T& element) {
    auto vertex_to_delete = adjacency_list.find(element);

    if (vertex_to_delete != adjacency_list.end()) {
        for (auto& [vertex, _] : adjacency_list) {
            remove_edge(vertex, element);
        }

        adjacency_list.erase(vertex_to_delete);
        return true;
    }

    return false;
}

template<class T>
bool Graph<T>::remove_edge(const T& u, const T& v) {
    bool is_removed = remove_edge_helper(u, v);
    if (!is_directed) {
        remove_edge_helper(v, u);
    }

    return is_removed;
}

template<class T>
bool Graph<T>::remove_edge_helper(const T& from, const T& to) {
    auto from_vertex = adjacency_list.find(from);

    if (from_vertex != adjacency_list.end()) {
        auto& adjacents = from_vertex->second;

        for (auto& adjacent = adjacents.begin(); adjacent != adjacents.end(); adjacent++) {
            if (adjacent->element == to) {
                adjacents.erase(adjacent);
                return true;
            }
        }
    }

    return false;
}

template<class T>
bool Graph<T>::has_edge(const T& u, const T& v) {
    auto it = adjacency_list.find(u);
    if (it == adjacency_list.end()) return false;

    for (auto& adjacent : it->second) {
        if (adjacent.element == v) {
            return true;
        }
    }

    return false;
}

template<class T>
int Graph<T>::get_weight(const T& u, const T& v) {
    auto it = adjacency_list.find(u);
    if (it == adjacency_list.end()) return INT_MAX;

    for (auto& adjacent : it->second) {
        if (adjacent.element == v) {
            return adjacent.weight;
        }
    }

    return INT_MAX;
}

template<class T>
std::vector<T> Graph<T>::breadth_first_search(const T& start) {
    std::unordered_set<T> visited;
    return breadth_first_search(start, visited);
}

// currently it adds time complexity overhead O(d log(d)) for each vertex, 
// where d is the degree of the vertex, because of sorting each adjacency list
template<class T>
std::vector<T> Graph<T>::breadth_first_search(const T& start, std::unordered_set<T>& visited) {
    if (adjacency_list.find(start) == adjacency_list.end()) return {};

    std::vector<T> result;
    std::queue<T> q;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        T vertex = q.front();
        q.pop();
        result.push_back(vertex);

        std::vector<Adjacent<T>> adjacents(adjacency_list[vertex].begin(), adjacency_list[vertex].end()); 
        std::sort(adjacents.begin(), adjacents.end(), [](Adjacent<T>& a, Adjacent<T>& b) {
            return a.element < b.element;
        });

        for (auto& adjacent : adjacents) {
            if (visited.find(adjacent.element) == visited.end()) {
                q.push(adjacent.element);
                visited.insert(adjacent.element);
            }
        }
    }

    return result;
}

template<class T>
std::vector<T> Graph<T>::full_breadth_first_search() {
    std::vector<T> result;
    std::unordered_set<T> visited;
    std::vector<T> vertices;

    for (auto& [vertex, _] : adjacency_list) {
        vertices.push_back(vertex);
    }
    std::sort(vertices.begin(), vertices.end());

    for (T vertex : vertices) {
        if (visited.find(vertex) == visited.end()) {
            std::vector<T> temp = breadth_first_search(vertex, visited);
            result.insert(result.end(), temp.begin(), temp.end());
        }
    }

    return result;
}

template<class T>
std::vector<T> Graph<T>::depth_first_search(const T& start) {
    std::unordered_set<T> visited;
    return depth_first_search(start, visited);
}

// currently it adds time complexity overhead O(d log(d)) for each vertex, 
// where d is the degree of the vertex, because of sorting each adjacency list
template<class T>
std::vector<T> Graph<T>::depth_first_search(const T& start, std::unordered_set<T>& visited) {
    if (adjacency_list.find(start) == adjacency_list.end()) return {};

    std::vector<T> result;
    std::stack<T> s;

    s.push(start);

    while (!s.empty()) {
        T vertex = s.top();
        s.pop();

        if (visited.find(vertex) == visited.end()) {
            result.push_back(vertex);
            visited.insert(vertex);

            std::vector<Adjacent<T>> adjacents(adjacency_list[vertex].begin(), adjacency_list[vertex].end()); 
            std::sort(adjacents.begin(), adjacents.end(), [](Adjacent<T>& a, Adjacent<T>& b) {
                return a.element > b.element;
            });

            for (auto& adjacent : adjacents) {
                if (visited.find(adjacent.element) == visited.end()) {
                    s.push(adjacent.element);
                }
            }
        }
    }

    return result;
}

template<class T>
std::vector<T> Graph<T>::full_depth_first_search() {
    std::vector<T> result;
    std::unordered_set<T> visited;
    std::vector<T> vertices;

    for (auto& [vertex, _] : adjacency_list) {
        vertices.push_back(vertex);
    }
    std::sort(vertices.begin(), vertices.end());

    for (T vertex : vertices) {
        if (visited.find(vertex) == visited.end()) {
            std::vector<T> temp = depth_first_search(vertex, visited);
            result.insert(result.end(), temp.begin(), temp.end());
        }
    }

    return result;
}

template<class T>
std::unordered_map<T, int> Graph<T>::dijkstra_shortest_path(const T& start, std::unordered_map<T, T>& parent) {
    std::unordered_set<T> visited;
    std::unordered_map<T, int> cost;
    std::priority_queue<std::pair<int, T>, std::vector<std::pair<int, T>>, std::greater<>> path;

    for (auto& [vertex, _] : adjacency_list) {
        cost[vertex] = INT_MAX;
    }

    cost[start] = 0;
    path.push({0, start});

    while (!path.empty()) {
        auto pair = path.top();
        path.pop();

        if (visited.find(pair.second) == visited.end()) {
            visited.insert(pair.second);

            for (auto& adjacent : adjacency_list[pair.second]) {
                if (visited.find(adjacent.element) == visited.end()) {
                    int newCost = cost[pair.second] + adjacent.weight;

                    if (newCost < cost[adjacent.element]) {
                        cost[adjacent.element] = newCost;
                        parent[adjacent.element] = pair.second;
                        path.push({cost[adjacent.element], adjacent.element});
                    }
                }
            }
        }
    }

    return cost;
}

template<class T>
void Graph<T>::print() {
    for (const auto& pair : adjacency_list) {
        const auto& adjacents = pair.second;
        auto last = std::prev(adjacents.end());

        std::cout << pair.first << " : ";

        for (auto adjacent = adjacents.begin(); adjacent != adjacents.end(); adjacent++) {
            std::cout << adjacent->element << "[" << adjacent->weight << "]";

            if (adjacent != last) {
                std::cout << ", ";
            }     
        }

        std::cout << std::endl;
    }
}

#endif
