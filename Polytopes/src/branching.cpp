#include "branching.hpp"
#include <iostream>
using namespace std;

// Función Branching
int branching(
    std::stack<std::tuple<int, int, int>>& Stack, 
    const std::vector<Edge>& Grafo, 
    const std::vector<char>& bitstring, 
    int lower_bound, int upper_bound, int num_nodes, DSU& dsu,
    std::vector<int>& wminus2) {

    if (lower_bound > upper_bound) return 0; // fracaso, intervalo inválido

    int w2size = 0;
    wminus2.clear();
    
    // Voy en reversa para que esten ordenados en el vector
    for (int i = Grafo.size()-1; i >= lower_bound; i--) {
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

    
    for (int j = lower_bound; j < upper_bound; j++) {
             
        if(w2size <= num_nodes-1){
            if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu, j-1, wminus2)) {
                Stack.push({lower_bound, upper_bound, j});
                return 1; // éxito
            }
        }

        // El actual se quita si estuvo
        // el siguiente se agrega al final
        if (!bitstring[j-1]) {
            wminus2.pop_back();
            w2size--;
        }
        
        if (!bitstring[j]) { // si el de ahora no estaba, ahora si está
            wminus2.push_back(j);
            w2size++;
        } else { // si el de ahora está entonces lo quito
            wminus2.pop_back();
            w2size--;
        }
    
    }

    if( w2size <= num_nodes-1 ){
        if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu, upper_bound-1, wminus2)) {
            Stack.push({lower_bound, upper_bound, upper_bound});
            return 1; // éxito
        }
    }
    return 0; // fracaso
}