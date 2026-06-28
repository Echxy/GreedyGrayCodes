#include "branching.hpp"
#include <iostream>
using namespace std;

// Función Branching
int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    const std::vector<Edge>& Grafo, 
    const std::vector<bool>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, DSU& dsu, 
    std::vector<int>& wminus2, std::vector<int>& w0) {

    if (lower_bound > upper_bound) return 0; // fracaso, intervalo inválido

    wminus2.clear();
    w0.clear();
    int w2size = 0;

    for (size_t j = 0; j < lower_bound-1; j++) w0.push_back(j);
    
    // Voy en reversa para que esten ordenados en el vector
    for (size_t i = Grafo.size()-1; i >= lower_bound; i--) {
        if(bitstring[i]) {
            wminus2.push_back(i);
            w2size++;
        }
    }

    // si es 0 el peso es -2 entonces la meto
    if (!bitstring[lower_bound-1]) {
        wminus2.push_back(lower_bound-1);
        w2size++;
    }
    
    for (int j = lower_bound; j <= upper_bound; j++) {


        if ( w2size <= num_nodes-1 && hasRestrictedSpanningTree(num_nodes,Grafo,dsu, wminus2, w0)) {
            Stack.push({lower_bound, upper_bound, j});
            return 1; // éxito
        }

        if (j < upper_bound) {
            w0.push_back(j-1); // tengo que agregar j-1 a los w0

            // El actual se quita si estuvo
            // el siguiente se agrega al final
            if (!bitstring[j-1]) {
                wminus2.pop_back();
                w2size--;
            }

            if (!bitstring[j]) {
                wminus2.push_back(j);
                w2size++;
            } else {
                wminus2.pop_back();
                w2size--;
            }
        }
    }
    return 0; // fracaso
}