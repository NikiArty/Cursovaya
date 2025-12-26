#include "Head.h"
#include <limits>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include <iostream>

const int INF = std::numeric_limits<int>::max();

Graph::Graph(int v) : vertices(v), dist(v, INF), parent(v, -1), cycleStart(-1) {}

void Graph::addEdge(int from, int to, int weight) {
    Edge e = { from, to, weight };
    edges.push_back(e);
}

bool Graph::findNegativeCycle() {
    std::fill(dist.begin(), dist.end(), INF);
    std::fill(parent.begin(), parent.end(), -1);
    dist[0] = 0;
    cycleStart = -1;

    for (int i = 0; i < vertices - 1; ++i) {
        bool updated = false;
        for (const auto& edge : edges) {
            if (dist[edge.from] < INF &&
                dist[edge.to] > dist[edge.from] + edge.weight) {
                dist[edge.to] = dist[edge.from] + edge.weight;
                parent[edge.to] = edge.from;
                updated = true;
            }
        }
        if (!updated) break;
    }

    for (const auto& edge : edges) {
        if (dist[edge.from] < INF &&
            dist[edge.to] > dist[edge.from] + edge.weight) {
            cycleStart = edge.to;
            return true;
        }
    }

    return false;
}

std::vector<int> Graph::getNegativeCycle() const {
    std::vector<int> cycle;
    if (cycleStart == -1) return cycle;

    int v = cycleStart;
    for (int i = 0; i < vertices; ++i) {
        v = parent[v];
    }

    int current = v;
    do {
        cycle.push_back(current);
        current = parent[current];
    } while (current != v);

    cycle.push_back(v);
    std::reverse(cycle.begin(), cycle.end());
    return cycle;
}

bool Graph::isEdgeInCycle(int from, int to) {
    std::vector<int> cycle = getNegativeCycle();
    if (cycle.empty()) return false;

    for (size_t i = 0; i < cycle.size() - 1; ++i) {
        if (cycle[i] == from && cycle[i + 1] == to) {
            return true;
        }
    }
    return false;
}

std::string Graph::generateDot(bool highlightCycle) const {
    std::stringstream ss;
    ss << "digraph G {\n";
    ss << "  rankdir=LR;\n";
    ss << "  node [shape=circle];\n\n";

    for (const auto& edge : edges) {
        ss << "  " << edge.from << " -> " << edge.to;
        ss << " [label=\"" << edge.weight << "\"";

        Graph* nonConstThis = const_cast<Graph*>(this);
        if (highlightCycle && nonConstThis->isEdgeInCycle(edge.from, edge.to)) {
            ss << " color=\"red\" penwidth=2.0";
        }

        ss << "];\n";
    }

    if (highlightCycle) {
        std::vector<int> cycle = getNegativeCycle();
        for (int v : cycle) {
            ss << "  " << v << " [color=\"red\", style=\"filled\", fillcolor=\"lightpink\"];\n";
        }
    }

    ss << "}\n";
    return ss.str();
}

bool Graph::generateGraphImage(const std::string& dotFilename, const std::string& imageFilename) const {
    std::string outputImage;
    if (imageFilename.empty()) {
        outputImage = dotFilename.substr(0, dotFilename.find_last_of('.')) + ".png";
    }
    else {
        outputImage = imageFilename;
    }

    std::string command = "dot -Tpng \"" + dotFilename + "\" -o \"" + outputImage + "\"";

    int result = system(command.c_str());
    if (result == 0) {
        std::cout << "Graph image created: " << outputImage << std::endl;
        return true;
    }
    else {
        std::cout << "Failed to create image. Ensure Graphviz is installed." << std::endl;
        std::cout << "Command: " << command << std::endl;
        return false;
    }
}