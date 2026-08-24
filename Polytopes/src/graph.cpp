#include "graph.hpp"
#include <numeric> // para el std::iota
#include <random>
#include <iostream>
#include <algorithm> // para std::count y std::swap


// Constructor: Pedimos la memoria dinámica UNA SOLA VEZ al sistema operativo
DSU::DSU(int n) {
    parent = new int[n];
    rank = new int[n];
    // Matemáticamente, un árbol recubridor no superará 'n' uniones base
    historial = new Cambio[n]; 
    reset(n);
}

// Destructor: Evita fugas de memoria (Memory Leaks) cuando el programa termine
DSU::~DSU() {
    delete[] parent;
    delete[] rank;
    delete[] historial;
}

// Reset: Limpia los arreglos. 
// (Nota: Gracias al Rollback, esto casi nunca deberías tener que llamarlo,
// excepto en la inicialización).
void DSU::reset(int n) {
    for(int i = 0; i < n; ++i) {
        parent[i] = i;
        rank[i] = 0;
    }
    hist_size = 0;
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

// // Realización del Kruskal Optimizado ultra optimizado, se asume que si hay arbol
void bucketKruskalRestricted(int num_nodes, const std::vector<Edge>& G, std::vector<int>& mst, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& wminus1, std::vector<int>& w0) {
    
    mst.clear();
    int edges_added = 0;

    for (int i: wminus2){
        if(dsu.unite(G[i].u, G[i].v)){
            mst.push_back(i); 
            edges_added++;
        }
        else{
            dsu.rollback(edges_added);
            return;
        }
    }


    if (edges_added == (num_nodes - 1)){
        dsu.rollback(edges_added);
        return; 
    } 

    // Veo el resto de los pesos
    for (int i: wminus1){
        if (dsu.unite(G[i].u, G[i].v)){
            mst.push_back(i);
            edges_added++;
            if (edges_added == num_nodes-1) {
                dsu.rollback(edges_added);
                return;
            }
        }
    }
    
    for (int i: w0){
        if (dsu.unite(G[i].u, G[i].v)){
            mst.push_back(i);
            edges_added++;
            if (edges_added == num_nodes-1) {
                dsu.rollback(edges_added);
                return;
            }
        }
    }
    return;
}

// Kruskal distinto, solo busca Si es que podría existir el arbol, pero no lo consigue
// Realmente es mucho más eficiente no crear los arreglos en buckets y tenerlos en if
// las llamadas de esta función son sin el peso -1
bool hasRestrictedSpanningTree(int n, const std::vector<Edge>& G, DSU& dsu, const int& w0, std::vector<int>& wminus2){

    int edges_added = 0;
    
    for (int i: wminus2){
        if (!dsu.unite(G[i].u, G[i].v)){
            dsu.rollback(edges_added);
            return false;
        }
        edges_added++;
    }

        if (edges_added == (n-1)){
        dsu.rollback(edges_added);
        return true; 
    } 


    for (int i = 0; i < w0; i++){
        if (dsu.unite(G[i].u, G[i].v)) {
            edges_added++;
            if (edges_added == (n-1)) {
                dsu.rollback(edges_added);
                return true;
            }
        }
    }
    dsu.rollback(edges_added);
    return false;
}

// Conseguir vector indicatriz, se usa booleano ya que es dinámico (para los grafos aleatorios)
int getIndicatorVector(int total_edges, const std::vector<int>& subset, std::vector<char>& indicator) {
    // assign de puros 0s, // recorre
    indicator.assign(total_edges, false);
    for (int id: subset) {
        indicator[id] = true;
    } 
    return 0;
}

// Checkeador de que es spanning tree
bool isSpanningTree(int num_nodes, const std::vector<Edge>& G, const std::vector<char>& indicator, DSU& dsu) {
    // std::count cuenta los 'true' en el vector dinámico
    // Check de conteo de aristas
    if (std::count(indicator.begin(), indicator.end(), true) != (num_nodes - 1)) {
        return false;
    }
    //dsu.reset();
    // check por union find
    int edges_added = 0;
    for (size_t i = 0; i < indicator.size(); ++i) {
        if (indicator[i]) {
            if (!dsu.unite(G[i].u, G[i].v)) {
                dsu.rollback(edges_added);
                return false; 
            }
            edges_added++;
  
        }
    }   
    dsu.rollback(edges_added);
    return true;
}


bool GreyCodeCheck(std::vector<char> mst1, std::vector<char>mst2){

    int diff = 0;
    for (int i = 0 ; i<mst1.size(); i++){
        if( mst1[i] ^ mst2[i] != 0){
            diff++;
        }
    }
    return diff == 2;
}