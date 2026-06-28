#pragma once
#include <vector>
#include <cmath>
#include <algorithm>

// Estructura del Edgelist
struct Edge {
    int u,v;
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
std::vector<int> bucketKruskalRestricted(int num_nodes, const std::vector<Edge>& G, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& wminus1, std::vector<int>& w0);
bool hasRestrictedSpanningTree(int n, const std::vector<Edge>& G, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& w0);

// Utilidades de Bitstring
std::vector<bool> getIndicatorVector(int total_edges, const std::vector<int>& subset);
bool isSpanningTree(int num_nodes, const std::vector<Edge>& fullEdgeList, const std::vector<bool>& indicator, DSU& dsu);

