#include <iostream>
#include <fstream>
#include <stack>
#include <tuple>
#include "include/graph.hpp"
#include "include/math_utils.hpp"
#include "include/branching.hpp"

using namespace std;


int main() {


    // variables iniciales
    int num_nodes = 5000;
    double p = 0.5;
    long long MAX_TXT = 1e4; // no quiero más de 10 mil árboles


    DSU global_dsu(num_nodes);
    std::vector<int> wminus2_global;
    std::vector<int> w0_global;
    std::vector<int> wminus1_global;

    std::vector<int> mst;
    mst.reserve(num_nodes-1);

    //std::vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    std::vector<Edge> Grafo = genErdosRenyi(num_nodes, p);

    int total_edges = Grafo.size();
    std::vector<char> bitstring_global;
    std::vector<char> bit2;
    bitstring_global.reserve(total_edges);


    //long long spanningTreeCount = countSpanningTrees(num_nodes, Grafo);
    std::cout << "Cantidad de aristas reales: " << total_edges << "\n";

    // // Preparo el archivo para darle el output
    // bool txtcheck = true;
    // std::ofstream archivo("Resultados/bitsetk5.txt");
    // if (txtcheck) {
    //     if (!archivo.is_open()) {
    //         std::cerr << "Error al abrir el archivo para escribir.\n";
    //         return 1;
    //     }
    // } else { std::cout << "Por tu bien no voy a crear el txt \n";}
    
    
    // Mi árbol inicial será un kruskal con solo pesos 0
    for (int i = 0; i < total_edges; i++) w0_global.push_back(i);
    bucketKruskalRestricted(num_nodes, Grafo, mst, global_dsu, wminus2_global, wminus1_global, w0_global);
    getIndicatorVector(total_edges, mst, bitstring_global);

    w0_global.clear();

    // Check
    if (isSpanningTree(num_nodes, Grafo, bitstring_global, global_dsu)) std::cout << "T0 es un arbol recubridor.\n";
    // else std::cout << "T0 NO es un arbol recubridor.\n";

    // if(txtcheck){
    //     for (bool bit : bitstring_global) archivo << (bit ? '1' : '0');
    //     archivo << '\n'; // Salto de línea para que quede un árbol por fila
    // }

    // Valores iniciales
    int lower_bound = 1;
    int upper_bound = total_edges;

    std::stack<std::tuple<int, int, int>> stack;
    long long conteo_arboles = 1;

    bit2 = bitstring_global;
    branching(stack, Grafo, bitstring_global, lower_bound, upper_bound, num_nodes, global_dsu, wminus2_global);
    while (!stack.empty() && conteo_arboles < MAX_TXT) {
        auto [lb, ub, beta] = stack.top();
        stack.pop();
        
        // En exito preparo para kruskal de hamming distance
        // si el bitstring en k=1 peso -1, k=0 peso 0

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

        // si el bitstring en k=1 peso -2, k=0 peso 1
        for (size_t k = beta; k < total_edges; k++){
            if (bitstring_global[k]) wminus2_global.push_back(k);
        }

        bucketKruskalRestricted(num_nodes, Grafo, mst,global_dsu, wminus2_global, wminus1_global, w0_global);
        getIndicatorVector(total_edges, mst, bitstring_global);

        // // check de gray code
        // if (!GreyCodeCheck(bit2, bitstring_global)){
        //     std::cout << "no es gc gg \n";
        //     for (bool b : bit2){ std::cout << b;} std::cout << "\n vs \n";
        //     for (bool b : bitstring_global) { std::cout << b;} std::cout << "\n";
        //     break; 
        // }

        bit2 = bitstring_global;
       
        
        // for (bool bit: bitstring_global){
        //     std::cout << (bit ? '1' : '0');
        // }
        // std::cout << "\n";
        
        //if(txtcheck){ for (bool bit : bitstring_global) { archivo << (bit ? '1' : '0');} archivo << '\n'; } 
        // if (!isSpanningTree(num_nodes, Grafo, bitstring_global, global_dsu)) {cout << "No es arbol\n"; break;}

        conteo_arboles++;

        branching(stack, Grafo, bitstring_global, beta + 1, ub, num_nodes, global_dsu,wminus2_global);
        branching(stack, Grafo, bitstring_global, 1, beta - 1, num_nodes, global_dsu,wminus2_global);
    }

    // archivo.close();
    
    std::cout << "Total de arboles recubridores encontrados: " << conteo_arboles << "\n";
    //std::cout << "Total de arboles segun Kirchhoff: " << spanningTreeCount << "\n";
    
    return 0;
}