#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <tuple>
#include <vector>
#include <cstdint>
#include "include/graph.hpp" // Asegúrate de que esto incluye tu struct Edge y makeCompleteGraph
#include "include/math_utils.hpp"
#include "include/branching.hpp"

using namespace std;


bool check_pivot_condition(const std::vector<bool>& t1, 
                           const std::vector<bool>& t2, 
                           const std::vector<Edge>& Grafo) {
    
    int diferencias = 0;
    int arista_saliente = -1;
    int arista_entrante = -1;

    // 1. Búsqueda simultánea de diferencias
    for (size_t i = 0; i < t1.size(); ++i) {
        if (t1[i] != t2[i]) {
            diferencias++;
            
            // OPTIMIZACIÓN CRÍTICA (Early Exit): 
            if (diferencias > 2) {
                return false; 
            }

            // Identificamos quién entra y quién sale
            if (t1[i]) {
                arista_saliente = i; // Estaba en T1, pero se apagó en T2
            } else {
                arista_entrante = i; // No estaba en T1, pero se encendió en T2
            }
        }
    }
    if (diferencias != 2) cout << "tonto\n";

    // 3. Verificación de la propiedad estructural (Compartir Vértice)
    const Edge& e_out = Grafo[arista_saliente];
    const Edge& e_in  = Grafo[arista_entrante];

    bool comparten_nodo = (e_out.u == e_in.u) || (e_out.u == e_in.v) ||
                          (e_out.v == e_in.u) || (e_out.v == e_in.v);

    return comparten_nodo;
}

int main() {
    int num_nodes = 6; 
    vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    int total_edges = Grafo.size();
    DSU global_dsu(num_nodes);

    // LEER LA LISTA DE SECUENCIAS
    string archivoEntrada = "Resultados/bitsetk6.txt";
    ifstream input(archivoEntrada);
    
    if (!input.is_open()) {
        cerr << "❌ Error: No se pudo abrir " << archivoEntrada << "\n";
        return 1;
    }

    vector<string> secuencias;
    string linea;
    while (getline(input, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!linea.empty()) secuencias.push_back(linea);
    }
    input.close();

    if (secuencias.size() < 2) {
        cerr << "⚠️ Se necesitan al menos 2 secuencias para validar una transición.\n";
        return 1;
    }

    //// Perdón codigo pero vamos a iterar en todas las secuencias


    for (size_t i = 0; i < secuencias.size(); i++) {

        bool pivote_exito = true;

        // Crear T0 
        std::vector<bool> binario;
        for (char c : secuencias[i]){
            binario.push_back(c == '1');
        }
        
        int lower_bound = 1;
        int upper_bound = total_edges;

        std::stack<std::tuple<int, int, int>> stack;

        branching(stack, Grafo, binario, lower_bound, upper_bound, num_nodes, global_dsu);
        std::vector<bool> bitstringA = binario;
        std::vector<bool> bitstringB = bitstringA;

        while (!stack.empty() && pivote_exito) {
            auto [lb, ub, beta] = stack.top();
            stack.pop();

            std::vector<bool>bitstringA = bitstringB;
            
            for (int k = 0; k < beta - 1; k++) Grafo[k].weight = bitstringA[k] ? -1 : 0;
            Grafo[beta - 1].weight = bitstringA[beta - 1] ? 1 : -2;
            for (int k = beta; k < Grafo.size(); k++) Grafo[k].weight = bitstringA[k] ? -2 : 1;

            std::vector<Edge> mst = bucketKruskalRestricted(num_nodes, Grafo, global_dsu);
            bitstringB = getIndicatorVector(total_edges, mst);

            if (bitstringA == bitstringB) cout << "imbecil\n";
            bool pivotcheck = check_pivot_condition(bitstringA, bitstringB, Grafo);
            if(!pivotcheck){
                // dio malo
                pivote_exito = false;
            } 
            branching(stack, Grafo, bitstringB, beta + 1, ub, num_nodes, global_dsu);
            branching(stack, Grafo, bitstringB, 1, beta - 1, num_nodes, global_dsu);

        }

        if (pivote_exito) {
            // Exito menciona string inicial ganadora
            cout << secuencias[i] << " es el ganador\n" ;
        }
        else{
            //cout << secuencias[i] << " perdedoffffffffffffffffffffffffr\n";
        }

    }

    return 0;
}