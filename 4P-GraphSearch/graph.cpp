/*
 * graph.cpp
 *
 * Method definitions for the graph class.
 *
 * Author: Ameen Johnson
 */

#include "graph.h"
#include <algorithm>
#include <queue>

graph::graph(int vertex_count) : _adjacency_list(vertex_count) {
    //
}

void graph::add_edge(int from, int to) {
    _adjacency_list[from].push_back(to);
}

std::vector<int> graph::find_shortest_path(int from, int to) {
    std::vector<bool> visited(_adjacency_list.size(), false);    
    
    // reverse tree
    std::vector<int> parent(_adjacency_list.size(), -1);
    
    std::queue<int> q;
    visited[from] = true;
    q.push(from);
    
    while (! q.empty()) {
        int current = q.front();
        q.pop();
        
        for (int neighbor : _adjacency_list[current]) {
            if (! visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                q.push(neighbor);
            }
        }
    }

    std::vector<int> path;
    
    if (visited[to]) {
        for (int current = to; current != -1; current = parent[current]) {
            path.push_back(current);
        }
        std::reverse(path.begin(), path.end());
    }
    return path;
}