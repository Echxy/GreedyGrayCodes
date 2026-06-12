#include <iostream>
#include <fstream>
#include <stack>
#include <tuple>
#include "include/graph.hpp"
#include "include/math_utils.hpp"
#include "include/branching.hpp"

using namespace std;
#define ull unsigned long long

int main() {
    // variables iniciales
    int num_nodes = 4;
    double p = 0.4;
    long long MAX_TXT = 10000; // no quiero más de 10 mil árboles
    DSU global_dsu(num_nodes);
    
    // Creo el grafo con mi método preferido y hago su conteo para checkear correctitud
    std::vector<Edge> Grafo = makeCompleteGraph(num_nodes);
    //std::vector<Edge> Grafo = genErdosRenyi(num_nodes, p);

    int total_edges = Grafo.size();
    std::cout << "Cantidad de aristas reales: " << total_edges << "\n";
    long long spanningTreeCount = countSpanningTrees(num_nodes, Grafo);

    // Preparo el archivo para darle el output

    bool txtcheck = spanningTreeCount <= MAX_TXT;
    std::ofstream archivo("Resultados/bitset.txt");
    if (txtcheck) {
        
        if (!archivo.is_open()) {
            std::cerr << "Error al abrir el archivo para escribir.\n";
            return 1;
        }
    } else { std::cout << "Por tu bien no voy a crear el txt \n";}
    
    // Mi árbol inicial será un kruskal con solo pesos 0
    std::vector<Edge> T0 = bucketKruskalRestricted(num_nodes, Grafo, global_dsu);
    
    // Obtenemos vector de booleanos de largo total_edges
    std::vector<bool> binario = getIndicatorVector(total_edges, T0);

    // Check
    if (isSpanningTree(num_nodes, Grafo, binario, global_dsu)) {
       std::cout << "T0 es un arbol recubridor.\n";
    } else {
        std::cout << "T0 NO es un arbol recubridor.\n";
    }

    if(txtcheck){
        for (bool bit : binario) {
            archivo << (bit ? '1' : '0');
        }
        archivo << '\n'; // Salto de línea para que quede un árbol por fila
    }
    // Valores iniciales
    int lower_bound = 1;
    int upper_bound = total_edges;

    // Partir el stack y conteo
    std::stack<std::tuple<int, int, int>> stack;
    ull conteo_arboles = 1;

    ///////////////////////////////////////


    branching(stack, Grafo, binario, lower_bound, upper_bound, num_nodes, global_dsu);
    std::vector<bool> bitstring = binario;

    while (!stack.empty()) {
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


        std::vector<Edge> mst = bucketKruskalRestricted(num_nodes, Grafo, global_dsu);
        bitstring = getIndicatorVector(total_edges, mst);


        if(txtcheck){
            for (bool bit : bitstring) {
                archivo << (bit ? '1' : '0');
            }
            archivo << '\n'; 
        }


        if (isSpanningTree(num_nodes, Grafo, bitstring, global_dsu)) {
            conteo_arboles++;
        } else {
            cout << "No es arbol\n";
            break;
        }

        branching(stack, Grafo, bitstring, beta + 1, ub, num_nodes, global_dsu);
        branching(stack, Grafo, bitstring, 1, beta - 1, num_nodes, global_dsu);
    }

    archivo.close();
    
    std::cout << "Total de arboles recubridores encontrados: " << conteo_arboles << "\n";
    std::cout << "Total de arboles segun Kirchhoff: " << spanningTreeCount << "\n";
    
    return 0;
}