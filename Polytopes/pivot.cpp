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
#include "include/extras.hpp"

using namespace std;

int main() {

    // Creo el completo
    int num_nodes = 4; 
    vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    int total_edges = Grafo.size();
    DSU global_dsu(num_nodes);
    std::vector<int> wminus2_global;
    std::vector<int> w0_global;
    std::vector<int> wminus1_global;
    std::vector<int> ww;

    std::vector<int> mst;
    mst.reserve(num_nodes-1);
    std::vector<char> bitstring_global;
    std::vector<char> bit2;
    bitstring_global.reserve(total_edges);



    // LEER LA LISTA DE SECUENCIAS
    string archivoEntrada = "Resultados/bitsetk4.txt";
    ifstream input(archivoEntrada);
    if (!input.is_open()) {
        cerr << "❌ Error: No se pudo abrir " << archivoEntrada << "\n";
        return 1;
    }


    // Separa en secuencias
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
        for (int i = 0; i < total_edges; i++) w0_global.push_back(i);
        
        std::vector<char> bitstring_global;
        std::vector<char> bit2;
        bit2.reserve(total_edges);
        std::vector<int> mst;
        for (char c : secuencias[i]){
            bitstring_global.push_back(c - '0');
        }



        w0_global.clear();
        
        int lower_bound = 1;
        int upper_bound = total_edges;

        std::stack<std::tuple<int, int, int>> stack;

        branching(stack, Grafo, bitstring_global, lower_bound, upper_bound, num_nodes, global_dsu,ww);

        bit2 = bitstring_global;

        while (!stack.empty() && pivote_exito) {
            auto [lb, ub, beta] = stack.top();
            stack.pop();

            bit2 = bitstring_global;
            
            wminus1_global.clear();
            wminus2_global.clear();
            w0_global.clear();

            for (int k = 0; k < beta-1; k++){
                if(bitstring_global[k]){
                    wminus1_global.push_back(k);
                } else{
                    w0_global.push_back(k);
                }
            }
            

            if(!bitstring_global[beta-1]) wminus2_global.push_back(beta-1);

            for( size_t k = beta; k < total_edges; k++){
                if (bitstring_global[k]) wminus2_global.push_back(k);
            }

            bucketKruskalRestricted(num_nodes, Grafo, mst, global_dsu, wminus2_global, wminus1_global, w0_global);
            getIndicatorVector(total_edges, mst, bitstring_global);


        

            if (bitstring_global == bit2) cout << "imbecil\n";
            bool pivotcheck = check_pivot_condition(bitstring_global, bit2, Grafo);
            if(!pivotcheck){
                // dio malo
                std::cout << "stringA: "; 
                for (char c: bitstring_global){
                    std::cout << static_cast<int>(c);
                };
                
                std::cout << " StringB: ";
                for (char c: bit2){
                    std::cout << static_cast<int>(c);
                };
                std::cout << "\n"; 
                pivote_exito = false;
            } 

            branching(stack, Grafo, bitstring_global, beta + 1, ub, num_nodes, global_dsu,ww);
            branching(stack, Grafo, bitstring_global, 1, beta - 1, num_nodes, global_dsu,ww);

        }

        if (pivote_exito) {
            // Exito menciona string inicial ganadora
            cout << secuencias[i] << " es el ganador\n" ;
        }
        else{
            cout << secuencias[i] << " perdedorrrrrrrrrrrrrrrrrrrrrrrrrrrr\n";
        }

    }

    return 0;
}