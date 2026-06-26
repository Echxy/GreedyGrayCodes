#include "graph.hpp"
#include <numeric> // para el std::iota
#include <random>
#include <iostream>
#include <algorithm> // para std::count
#include <deque>


// Creación del grafo completo y entrega su edgelist
std::vector<Edge> makeCompleteGraph(int n) {
    std::vector<Edge> edges;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) { 
        edges.push_back({i, j, 0}); }
    }
    return edges;
}

std::vector<Edge> genErdosRenyi(int num_nodes, double proba) {
    std::vector<Edge> edgelist;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> probDist(0.0, 1.0);
    int edgeId = 0;
    for (int u = 0; u < num_nodes; u++) {
        for (int v = u + 1; v < num_nodes; v++) {
            if (probDist(gen) <= proba) {
                edgelist.push_back({u, v, 0});
            }
        }
    }
    return edgelist;
}


// 3. Función constructora de la lista de adyacencia
// El golazo es que está la necesidad del "nodo maestro" que será el 0 
// Este nodo esta con todos
std::vector<std::vector<AdjEdge>> build_adjacency_list(int n, const std::vector<Edge>& Grafo) {
    std::vector<std::vector<AdjEdge>> adj(n+1);
    // Poblamos la lista iterando sobre el EdgeList
    for (int i=0 ;  i < Grafo.size(); i++) {
        adj[Grafo[i].u].push_back({Grafo[i].v, i});
        adj[Grafo[i].v].push_back({Grafo[i].u, i});
    }
    return adj;
}

std::vector<bool> getIndicatorVector(int total_edges, const std::vector<int>& mst_result){
    std::vector<bool> indicator(total_edges, false);
    for (const int& e : mst_result){ indicator[e] = true;}
    return indicator;
}

void explore_zero_components(int n, int start_node, const  std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo,
std::vector<bool>& visited, std::vector<int> mst_result, std::deque<AdjEdge>& dq ){
    
    
    
    std::vector<int> q0; // visitados
    q0.push_back(start_node); // el inicial
    visited[start_node] = true;

    int head = 0;
    while(head < (int)q0.size()) {
        int curr = q0[head++];

        for (const auto& e : adj[curr]) {
            int weight = Grafo[e.index].weight;

            if (weight == 1) continue; // Peso maximo ignorar 

            if (!visited[e.to]) { // Si lo ha sido visitado

                if (weight == -2) { // peso 0 es peso trivial (se añade)
                    visited[e.to] = true;
                    mst_result.push_back(e.index);
                    q0.push_back(e.to);
                } 
                else if (weight == -1) { dq.push_front(e);}
                else if (weight == 0) { dq.push_back(e); }
            }
        }
    }
}


std::vector<int> mst01bfs(int n, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo) {
    std::vector<bool> visited(n, false); // lista de visitados
    std::vector<int> mst_result; // lista de indices de aristas del mst 
    std::deque<AdjEdge> dq; // cola de lista de adyacencia

    // Función lambda para desde nodo 0
    explore_zero_components(0,n,adj,Grafo,visited,mst_result,dq); // parte el bfs desde el nodo 0
    if( mst_result.size() >=  n - 1) return {};
    while (!dq.empty()) {
        AdjEdge curr = dq.front();
        dq.pop_front();

        // Validamos si el nodo destino ya fue incorporado al MST
        if (!visited[curr.to]) {
            mst_result.push_back(curr.index);
            explore_zero_components(curr.to, n, adj,Grafo, visited, mst_result,dq);
        }
    }
    
    // Este retorno es la lista de indices de aristas que componen el mst
    return mst_result;
}

// check existencia
bool spanningtTree01bfs(int n, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo) {
    std::vector<bool> visited(n, false); // lista de visitados
    std::vector<int> mst_result; // lista de indices de aristas del mst 
    std::deque<AdjEdge> dq; // cola de lista de adyacencia

    // Función lambda para desde nodo 0
    auto explore_zero_components = [&](int start_node) {
        std::vector<int> q0; // visitados
        q0.push_back(start_node); // el inicial
        visited[start_node] = true;

        int head = 0;
        while(head < (int)q0.size()) {
            int curr = q0[head++];

            for (const auto& e : adj[curr]) {
                int weight = Grafo[e.index].weight;

                if (weight == 1) continue; // Peso maximo ignorar 
                
                if (!visited[e.to]) { // Si lo ha sido visitado

                    if (weight == -2) { // peso 0 es peso trivial (se añade)
                        visited[e.to] = true;
                        mst_result.push_back(e.index);
                        q0.push_back(e.to);
                    } 
                    else if (weight == -1) { dq.push_front(e);}
                    else if (weight == 0) { dq.push_back(e); }
                }
            }
        }
    };

    explore_zero_components(0); // parte el bfs desde el nodo 0
    
    if( mst_result.size() >=  n - 1) return false;
    while (!dq.empty()) {
        AdjEdge curr = dq.front();
        dq.pop_front();

        // Validamos si el nodo destino ya fue incorporado al MST
        if (!visited[curr.to]) {
            mst_result.push_back(curr.index);
            explore_zero_components(curr.to);
        }
    }
    
    
    //std::cout << "mst tamaño " << mst_result.size() << "\n";
    return mst_result.size() == n-1;
}

// Checkeador de que es spanning tree
bool isSpanningTree(int num_nodes, const std::vector<std::vector<AdjEdge>>& adj, const std::vector<Edge>& Grafo, const std::vector<bool>& indicator) {

    if (std::count(indicator.begin(), indicator.end(), true) != (num_nodes - 1)) { return false; }

    std::vector<bool> visited(num_nodes, false); // lista de visitados
    std::deque<AdjEdge> dq; // cola de lista de adyacencia
    int peo = 0;

    // Función lambda para desde nodo 0

    std::vector<int> q0; // visitados
    q0.push_back(0); // el inicial
    visited[0] = true;

    int head = 0;
    while(head < (int)q0.size()) {
        int curr = q0[head++];

        for (const auto& e : adj[curr]) {

            if (indicator[e.index] == 0){ continue; }
    
            if (!visited[e.to]) { visited[e.to] = true;
                ++peo; q0.push_back(e.to);
                
                 } 
            }
        }
    //std::cout << "este es peo " << peo << "\n";
    return peo == num_nodes-1;

}
