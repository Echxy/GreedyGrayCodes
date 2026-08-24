#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <stack>
#include <tuple>
#include <vector>
#include <cstdint>
#include "include/graph.hpp" // Asegúrate de que esto incluye tu struct Edge y makeCompleteGraph
#include "include/math_utils.hpp"
#include "include/branching.hpp"
#include "include/extras.hpp"


int main() {

    bool txtcheck = true;
    int n = 5;
    std::vector<Edge> G = { {2, 3}, {1, 3} ,{3, 4} ,{0, 3} ,{0, 4} ,{0, 1} ,{0, 2} ,{2, 4} ,{1, 2}, {1, 4} };


    std::ofstream archivo("Resultados/pivotbitsetk5.txt");
    if (!archivo.is_open()) {
    std::cerr << "Error al abrir el archivo para escribir.\n";
    return 1;
    }
 
    DSU global_dsu(n);
    std::vector<int> wminus2_global;
    std::vector<int> w0_global;
    std::vector<int> wminus1_global;
    std::vector<int> ww;
    std::vector<int> mst;
    mst.reserve(n-1);
    int total_edges = G.size();
    std::vector<char> bitstring_global;
    std::vector<char> bit2;
    bitstring_global.reserve(total_edges);


    bitstring_global = {1,1,1,1,0,0,0,0,0,0};


    if(txtcheck){
        for (bool bit : bitstring_global) archivo << (bit ? '1' : '0');
        archivo << '\n'; // Salto de línea para que quede un árbol por fila
    }

    if (isSpanningTree(n, G, bitstring_global, global_dsu)) std::cout << "T0 es un arbol recubridor.\n";

    int lower_bound = 1;
    int upper_bound = total_edges;
    std::stack<std::tuple<int, int, int>> stack;
    
    bool pivote_exito = true;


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

            bucketKruskalRestricted(n, G, mst, global_dsu, wminus2_global, wminus1_global, w0_global);
            getIndicatorVector(total_edges, mst, bitstring_global);


            
            bool pivotcheck = check_pivot_condition(bitstring_global, bit2, G);
            
            if(!pivotcheck){
                // dio malo
                // std::cout << "stringA: "; 
                // for (char c: bitstring_global){
                //     std::cout << static_cast<int>(c);
                // };
                
                // std::cout << " StringB: ";
                // for (char c: bit2){
                //     std::cout << static_cast<int>(c);
                // };
                // std::cout << "\n"; 
                pivote_exito = false;
            } 

            if(txtcheck){
            for (bool bit : bitstring_global) archivo << (bit ? '1' : '0');
            archivo << '\n'; // Salto de línea para que quede un árbol por fila
    }

            branching(stack, G, bitstring_global, beta + 1, ub, n, global_dsu,ww);
            branching(stack, G, bitstring_global, 1, beta - 1, n, global_dsu,ww);

    }

        if (pivote_exito) {

            std::cout <<  " es ganador\n" ;
            
        }
        else{
            std::cout << " perdedorrrrrrrrrrrrrrrrrrrrrrrrrrrr\n";
        }
        
    return 0;

}

