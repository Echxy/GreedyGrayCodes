#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

// Estructura del Edgelist
struct Edge {
    int index;
    int u;
    int v;
    int weight;
};

// Estructura del unionfind para kruskal
struct DSU {
    std::vector<int> parent;
    std::vector<int> rank;

    DSU(int n);
    int find(int i);
    bool unite(int i, int j);
    void reset();
};


// Generadores
std::vector<Edge> makeCompleteGraph(int n);
std::vector<Edge> genErdosRenyi(int num_nodes, double proba);

// Algoritmos base
std::vector<Edge> bucketKruskalRestricted(int num_nodes, const std::vector<Edge>& edgeList, DSU& dsu);
bool hasRestrictedSpanningTree(int num_nodes, const std::vector<Edge>& edgeList, DSU& dsu);

// Utilidades de Bitstring
std::vector<bool> getIndicatorVector(int total_edges, const std::vector<Edge>& subset);
bool isSpanningTree(int num_nodes, const std::vector<Edge>& fullEdgeList, const std::vector<bool>& indicator, DSU& dsu);

