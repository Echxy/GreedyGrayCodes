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
    int num_nodes = 1000;
    double p = 0.3;
    long long MAX_TXT = 10e3; // no quiero más de 10 mil árboles

    DSU global_dsu(num_nodes);
    std::vector<int> wminus2_global;
    std::vector<int> w0_global;
    std::vector<int> wminus1_global;


    std::vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    //std::vector<Edge> Grafo = genErdosRenyi(num_nodes, p);

    int total_edges = Grafo.size();
    //wminus2_global.reserve(total_edges);
    //w0_global.reserve(total_edges);


    //long long spanningTreeCount = countSpanningTrees(num_nodes, Grafo);
    //std::cout << "Cantidad de aristas reales: " << total_edges << "\n";

    // // Preparo el archivo para darle el output
    // bool txtcheck = false;
    // std::ofstream archivo("Resultados/bitsetk5.txt");
    // if (txtcheck) {
    //     if (!archivo.is_open()) {
    //         std::cerr << "Error al abrir el archivo para escribir.\n";
    //         return 1;
    //     }
    // } else { std::cout << "Por tu bien no voy a crear el txt \n";}
    
    
    // Mi árbol inicial será un kruskal con solo pesos 0
    for (int i = 0; i < total_edges; i++) w0_global.push_back(i);
    std::vector<int> T0 = bucketKruskalRestricted(num_nodes, Grafo, global_dsu, wminus2_global, wminus1_global, w0_global);
    std::vector<bool> binario = getIndicatorVector(total_edges, T0);

    w0_global.clear();

    // Check
    // if (isSpanningTree(num_nodes, Grafo, binario, global_dsu)) std::cout << "T0 es un arbol recubridor.\n";
    // else std::cout << "T0 NO es un arbol recubridor.\n";

    // if(txtcheck){
    //     for (bool bit : binario) archivo << (bit ? '1' : '0');
    //     archivo << '\n'; // Salto de línea para que quede un árbol por fila
    // }

    // Valores iniciales
    int lower_bound = 1;
    int upper_bound = total_edges;

    std::stack<std::tuple<int, int, int>> stack;
    long long conteo_arboles = 1;

   
    branching(stack, Grafo, binario, lower_bound, upper_bound, num_nodes, global_dsu,wminus2_global,w0_global);
    std::vector<bool> bitstring = binario;
    while (!stack.empty() && conteo_arboles < MAX_TXT) {
        auto [lb, ub, beta] = stack.top();
        stack.pop();
        
        // En exito preparo para kruskal de hamming distance
        // si el bitstring en k=1 peso -1, k=0 peso 0

         wminus1_global.clear();
         wminus2_global.clear();
         w0_global.clear();


        for (int k = 0; k < beta-1; k++){
            if(bitstring[k]){
                wminus1_global.push_back(k);
            } else{
                w0_global.push_back(k);
            }
        }
        // for (int k = 0; k < beta - 1; k++) { Grafo[k].weight = -bitstring[k];}
        //Grafo[beta - 1].weight = 3*bitstring[beta - 1] -2;
        if(!bitstring[beta-1]) wminus2_global.push_back(beta-1);

        // si el bitstring en k=1 peso -2, k=0 peso 1
        for (size_t k = beta; k < total_edges; k++){
            if (bitstring[k]) wminus2_global.push_back(k);
        }

        //for (size_t k = beta; k < Grafo.size(); k++) { Grafo[k].weight = -3*bitstring[k] +1; }


        std::vector<int> mst = bucketKruskalRestricted(num_nodes, Grafo, global_dsu, wminus2_global, wminus1_global, w0_global);
        bitstring = getIndicatorVector(total_edges, mst);
       
        


        // if(txtcheck){ for (bool bit : bitstring) { archivo << (bit ? '1' : '0'); archivo << '\n';}} 
        // if (!isSpanningTree(num_nodes, Grafo, bitstring, global_dsu)) {cout << "No es arbol\n"; break;}

        conteo_arboles++;
        branching(stack, Grafo, bitstring, beta + 1, ub, num_nodes, global_dsu,wminus2_global, w0_global);
        branching(stack, Grafo, bitstring, 1, beta - 1, num_nodes, global_dsu, wminus2_global, w0_global);
    }

    //archivo.close();
    
    std::cout << "Total de arboles recubridores encontrados: " << conteo_arboles << "\n";
    //std::cout << "Total de arboles segun Kirchhoff: " << spanningTreeCount << "\n";
    
    return 0;
}