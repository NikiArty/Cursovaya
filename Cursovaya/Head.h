#ifndef HEAD_H
#define HEAD_H

#include <vector>
#include <string>

struct Edge {
    int from;
    int to;
    int weight;
};

class Graph {
private:
    int vertices;
    std::vector<Edge> edges;
    std::vector<int> dist;
    std::vector<int> parent;
    int cycleStart;

    bool isEdgeInCycle(int from, int to);

public:
    Graph(int v);
    void addEdge(int from, int to, int weight);
    bool findNegativeCycle();
    std::vector<int> getNegativeCycle() const;
    std::string generateDot(bool highlightCycle = false) const;
    bool generateGraphImage(const std::string& dotFilename, const std::string& imageFilename = "") const;
};

#endif