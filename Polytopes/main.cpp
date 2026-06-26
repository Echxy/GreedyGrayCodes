#include <iostream>
#include <fstream>
#include <stack>
#include <tuple>
#include "include/graph.hpp"
#include "include/math_utils.hpp"
#include "include/branching.hpp"

using namespace std;
#define ull unsigned long long


const int num_nodes = 4; // variables iniciales
const double p = 0.5; // Probabilidad
const long long MAX_TXT = 10000000000; // no quiero más de 10 mil árboles


int main() {
    
    std::vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    //std::vector<Edge> Grafo = genErdosRenyi(num_nodes, p);

    std::vector<std::vector<AdjEdge>> global_adj = build_adjacency_list(num_nodes, Grafo);
    int total_edges = Grafo.size();
    long long spanningTreeCount = countSpanningTrees(num_nodes, Grafo);
    //std::cout << "Cantidad de aristas reales: " << total_edges << "\n";

    
    // Preparo el archivo para darle el output
    bool txtcheck = spanningTreeCount <= MAX_TXT;
    std::ofstream archivo("Resultados/bitsetk4.txt");
    if (txtcheck) {
        
        if (!archivo.is_open()) {
            std::cerr << "Error al abrir el archivo para escribir.\n";
            return 1;
        }
    } else { std::cout << "Por tu bien no voy a crear el txt \n";}
    
    // Mi árbol inicial será un kruskal con solo pesos 0
    
    std::vector<int> T0 = mst01bfs(num_nodes, global_adj, Grafo);

    // Obtenemos vector de booleanos de largo total_edges
    std::vector<bool> binario = getIndicatorVector(total_edges, T0);


    // Check
    if (isSpanningTree(num_nodes, global_adj, Grafo, binario)) {
       std::cout << "T0 es un arbol recubridor.\n";
        for (bool bit: binario) { std::cout << (bit ? '1' : '0'); } 
        std::cout << "\n";
    } else {
        std::cout << "T0 NO es un arbol recubridor.\n";
        for (bool bit: binario) { std::cout << (bit ? '1' : '0'); } 
        std::cout << "\n";
    }

    if(txtcheck){
        for (bool bit : binario) { archivo << (bit ? '1' : '0'); }
        archivo << '\n'; 
    }

    // Valores iniciales
    int lower_bound = 1;
    int upper_bound = total_edges;

    // Partir el stack y conteo
    std::stack<std::tuple<int, int, int>> stack;
    ull conteo_arboles = 1;

    ///////////////////////////////////////


    branching(stack, Grafo, binario, lower_bound, upper_bound, num_nodes, 
        global_adj);
    std::vector<bool> bitstring = binario;

    while (!stack.empty() && conteo_arboles <= MAX_TXT ) {
        auto [lb, ub, beta] = stack.top();
        stack.pop();
        
        
        // En exito preparo para kruskal de hamming distance

        // si el bitstring en k es 0 entonces  peso 0
        // si el bitstring en k es 1 entonces  peso -1
        for (int k = 0; k < beta - 1; k++) {
            Grafo[k].weight = bitstring[k] ? -1 : 0;
        }

        Grafo[beta - 1].weight = bitstring[beta - 1] ? 1 : -2;

        // si el bitstring en k es 0 entonces  peso -1
        // si el bitstring en k es 1 entonces  peso -2
        for (size_t k = beta; k < Grafo.size(); k++) {
            Grafo[k].weight = bitstring[k] ? -2 : 1;
        }

        for (auto& edge : Grafo) {std::cout << edge.weight;}
        std::cout << std::endl;
        std::vector<int> mst = mst01bfs(num_nodes, global_adj, Grafo);

        bitstring = getIndicatorVector(total_edges, mst);


        if(txtcheck){ for (bool bit : bitstring) { archivo << (bit ? '1' : '0'); }
            archivo << '\n'; 
            for (bool bit : bitstring) { std::cout << (bit ? '1' : '0'); }
            std::cout << "\n";
        }


        if (isSpanningTree(num_nodes, global_adj, Grafo, bitstring)) { conteo_arboles++;} 
        else { cout << "No es arbol\n"; break; }

        branching(stack, Grafo, bitstring, beta + 1, ub, num_nodes, global_adj);
        branching(stack, Grafo, bitstring, 1, beta - 1, num_nodes, global_adj);
    }

    archivo.close();
    
    std::cout << "Total de arboles recubridores encontrados: " << conteo_arboles << "\n";
    std::cout << "Total de arboles segun Kirchhoff: " << spanningTreeCount << "\n";
    
    return 0;
}