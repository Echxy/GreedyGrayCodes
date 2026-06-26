#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue>

// Estructura del Edgelist
struct Edge {
    int u,v;
    int weight;
};

// Estructura optimizada para la lista de adyacencia
struct AdjEdge {
    int to;
    int index;
};

// Crear lista de adyacencia
std::vector<std::vector<AdjEdge>> build_adjacency_list(int n, const std::vector<Edge>& edges);

// Generadores
std::vector<Edge> makeCompleteGraph(int n);
std::vector<Edge> genErdosRenyi(int num_nodes, double proba);

// Algoritmos base
std::vector<int> mst01bfs(int n, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo);
bool spanningtTree01bfs(int n, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo);


// Utilidades de Bitstring
std::vector<bool> getIndicatorVector(int total_edges, const std::vector<int>& mst_result);
bool isSpanningTree(int num_nodes, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo, const std::vector<bool>& indicator);

