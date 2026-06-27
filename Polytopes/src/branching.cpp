#include "branching.hpp"
#include <iostream>
using namespace std;

// Función Branching
int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    std::vector<Edge>& Grafo, 
    const std::vector<bool>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, DSU& dsu) {

    if (lower_bound > upper_bound) return 0; // fracaso, intervalo inválido

    for (auto& edge : Grafo) edge.weight = 0; // Todo peso en 0

    Grafo[lower_bound-1].weight = 3*bitstring[lower_bound-1]-2;
    for (size_t i = lower_bound; i < Grafo.size(); i++) {
        Grafo[i].weight = -3*bitstring[i] + 1;
    }
  
    for (int j = lower_bound; j <= upper_bound; j++) {
        
        // push
        if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu)) {
            Stack.push({lower_bound, upper_bound, j});
            return 1; // éxito
        }

        if (j < upper_bound) {
            Grafo[j-1].weight = 0; // El pivote actual se apaga
            Grafo[j].weight = 3*bitstring[j] -2; // El siguiente toma la lógica inversa
        }
    }
    return 0; // fracaso
}