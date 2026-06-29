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
    int w2realsize = 0;
    int marca = lower_bound-1;
    
    // Voy en reversa para que esten ordenados en el vector
    for (int i = Grafo.size()-1; i >= lower_bound; i--) {
        if(bitstring[i]) {
            if (dsu.unite(Grafo[i].u, Grafo[i].v)){ 
                wminus2.push_back(i);
                w2realsize++; 
                w2size++;
            } else{
                marca = i;
            }
        }
    }

    // si es 0 el peso es -2 entonces la meto
    if (!bitstring[marca]) {
        if (dsu.unite(Grafo[marca].u , Grafo[marca].v )){ 
            wminus2.push_back(marca);
            w2realsize++;
        } 
        w2size++;
    }
    
    for (int j = marca+1; j < upper_bound; j++) {
             
        if( w2realsize == w2size && w2size <= num_nodes-1){
            if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu, j-1, w2realsize)) {
                Stack.push({lower_bound, upper_bound, j});
                dsu.rollback(w2realsize);
                wminus2.clear();
                return 1; // éxito
            }
        }

        // El actual se quita si estuvo
        // el siguiente se agrega al final
        if (!bitstring[j-1]) {
            if (w2realsize > 0 && wminus2.back() == j-1){ // este estaba en el DSU 
                dsu.rollback(1);
                wminus2.pop_back();
                w2realsize--;
            }
            w2size--;
        }

        if (!bitstring[j]) { // si el de ahora no estaba, ahora si está
            if  (dsu.unite(Grafo[j].u , Grafo[j].v )){ 
                wminus2.push_back(j);
                w2realsize++;
                }
            w2size++;
        } else { // si el de ahora está entonces lo quito
            if (w2realsize > 0 && wminus2.back() == j){ // estaba en el dsu
                dsu.rollback(1);
                wminus2.pop_back();
                w2realsize--;
            }
            w2size--;
        }
    
    }

    if( w2realsize == w2size && w2size <= num_nodes-1){
        if (hasRestrictedSpanningTree(num_nodes,Grafo,dsu, upper_bound-1, w2realsize)) {
            Stack.push({lower_bound, upper_bound, upper_bound});
            dsu.rollback(w2realsize);
            return 1; // éxito
        }
    }



    dsu.rollback(w2realsize);
    wminus2.clear();
    return 0; // fracaso
}