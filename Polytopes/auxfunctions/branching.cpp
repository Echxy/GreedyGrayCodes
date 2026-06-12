#include "branching.hpp"


// Función Branching
int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    std::vector<Edge>& Grafo, 
    const std::vector<bool>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, DSU& dsu) {

    if (lower_bound > upper_bound) return 0; // fracaso, intervalo inválido

    // Todo peso en 0
    for (auto& edge : Grafo) edge.weight = 0;

    Grafo[lower_bound-1].weight = bitstring[lower_bound-1] ? 1 : -2;
    for (size_t i = lower_bound; i < Grafo.size(); i++) {
        Grafo[i].weight = bitstring[i] ? -2 : 1;
    }
  
    for (int j = lower_bound; j <= upper_bound; j++) {
        
        

        // Kruskal
        //std::vector<Edge> mst = bucketKruskalRestricted(num_nodes, Grafo, dsu);
        
        // push
        if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu)) {
            Stack.push({lower_bound, upper_bound, j});
            return 1; // éxito
        }

        if (j < upper_bound) {
            Grafo[j-1].weight = 0; // El pivote actual se apaga
            Grafo[j].weight = bitstring[j] ? 1 : -2; // El siguiente toma la lógica inversa
        }


    }
    return 0; // fracaso
}