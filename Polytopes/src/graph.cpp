#include "graph.hpp"
#include <numeric> // para el std::iota
#include <random>
#include <iostream>
#include <algorithm> // para std::count


// Union Find
DSU::DSU(int n) {
    parent.resize(n);
    rank.resize(n);
    reset(); // init
}

int DSU::find(int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent[i]);
}

bool DSU::unite(int i, int j) {
    int root_i = find(i);
    int root_j = find(j);

    if (root_i != root_j) {
        if (rank[root_i] < rank[root_j]) {
            parent[root_i] = root_j;
        } else if (rank[root_i] > rank[root_j]) {
            parent[root_j] = root_i;
        } else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
        return true; 
    }
    return false; 
}

void DSU::reset() {
    std::iota(parent.begin(), parent.end(), 0);
    std::fill(rank.begin(), rank.end(), 0);
}


// Creación del grafo completo y entrega su edgelist
std::vector<Edge> makeCompleteGraph(int n) {
    std::vector<Edge> edges;
    int id = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            edges.push_back({i, j});
            id++;
        }
    }
    return edges;
}

// Creación del grafo aleatorio y entrega su edgelist
std::vector<Edge> genErdosRenyi(int num_nodes, double proba) {
    std::vector<Edge> edgelist;
    int edgeId = 0;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> probDist(0.0, 1.0);

    for (int u = 0; u < num_nodes; u++) {
        for (int v = u + 1; v < num_nodes; v++) {
            if (probDist(gen) <= proba) {
                edgelist.push_back({u, v});
                edgeId++;
            }
        }
    }
    return edgelist;
}

// // Realización del Kruskal Optimizado
std::vector<int> bucketKruskalRestricted(int num_nodes, const std::vector<Edge>& G, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& wminus1, std::vector<int>& w0) {
    
    dsu.reset(); // reset
    std::vector<int> mst;
    mst.reserve(num_nodes-1);
    int edges_added = 0;
    
    for (int i: wminus2){
        if (!dsu.unite(G[i].u, G[i].v)) return {};
        mst.push_back(i); 
        edges_added++;
    }

    if (edges_added > (num_nodes - 1)) return {};
    if (edges_added == (num_nodes - 1)) return mst; 

    // Veo el resto de los pesos
    for (int i: wminus1){
        if (dsu.unite(G[i].u, G[i].v)){
            mst.push_back(i);
            edges_added++;
            if (edges_added == num_nodes-1) return mst;
        }
    }
    
    for (int i: w0){
        if (dsu.unite(G[i].u, G[i].v)){
            mst.push_back(i);
            edges_added++;
            if (edges_added == num_nodes-1) return mst;
        }
    }
    return {};
}

// Kruskal distinto, solo busca Si es que podría existir el arbol, pero no lo consigue
// Realmente es mucho más eficiente no crear los arreglos en buckets y tenerlos en if
// las llamadas de esta función son sin el peso -1

bool hasRestrictedSpanningTree(int n, const std::vector<Edge>& G, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& w0){

    dsu.reset();
    int edges_added = 0;

    for (int i: wminus2){
        if (!dsu.unite(G[i].u, G[i].v)) return false; 
        edges_added++;
    }

    if (edges_added > n-1) return false;
    if (edges_added == n-1) return true;

    for (int i: w0){
        if (dsu.unite(G[i].u, G[i].v)) {
            edges_added++;
            if (edges_added == n-1) return true;
        }
    }
    return edges_added == n-1;
}

// Conseguir vector indicatriz, se usa booleano ya que es dinámico (para los grafos aleatorios)
std::vector<bool> getIndicatorVector(int total_edges, const std::vector<int>& subset) {

    // init de puros 0s
    std::vector<bool> indicator(total_edges, false);
    
    // recorre
    for (int id: subset)  {
        indicator[id] = true;
    } 
    return indicator;
}

// Checkeador de que es spanning tree
bool isSpanningTree(int num_nodes, const std::vector<Edge>& G, const std::vector<bool>& indicator, DSU& dsu) {
    // std::count cuenta los 'true' en el vector dinámico
    // Check de conteo de aristas
    if (std::count(indicator.begin(), indicator.end(), true) != (num_nodes - 1)) {
        return false;
    }
    dsu.reset();
    // check por union find
    
    for (size_t i = 0; i < indicator.size(); ++i) {
        if (indicator[i]) {
            if (!dsu.unite(G[i].u, G[i].v)) {
                return false; 
            }
        }
    }   
    return true;
}


