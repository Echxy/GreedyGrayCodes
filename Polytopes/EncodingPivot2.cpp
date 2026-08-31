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

#include <random>

using namespace std;


// Creación del grafo completo y entrega su edgelist
std::vector<Edge> makeCompleteGraphinv(int n) {
    std::vector<Edge> edges;
    for (int i = n-1; i > 0; i--) {
        for (int j = i - 1; j >= 0; j--) {
            edges.push_back({i, j});
        }
    }
    return edges;
}


// Tengo que ocupar el permutador para crear el archivo
// luego leerlo y para cada iteración crear un kset y correr pivot.cpp sobre él 

int main() {

    int n = 6;
    int iterlimit = 10000000; // limite de iteraciones



    std::vector<Edge> L0 = makeCompleteGraph(n); // vector inicial 
    
    // Función para ordenar permutaciones
    auto compareEdges = [](const Edge& a, const Edge& b){
        if (a.v != b.v) return a.v > b.v;
        return a.u > b.u;
    };

    std::sort(L0.begin(), L0.end(), compareEdges);

    string archivoSalida = "Resultados/ConfiguracionesPivoteK6.txt"; // Archivo de output 
    std::ofstream archivo(archivoSalida);

    std::random_device rd;
    std::mt19937 g(rd());
    
    // Iterar por cada permutación 
    bool logro = false;
    int p = 0;
    // do{ 
   
    //     std::vector<Edge> G;
    //     G = L0;
    //     std::string Tlist = Pivot_check(G,n);


    //     // Esto es equivalente a éxito
    //     if(!Tlist.empty()){
    //         std::istringstream inpute(Tlist);
    //         std::vector<std::string> listares;
    //         std::string linres;

    //         while (getline(inpute, linres)) {
    //             if (!linres.empty() && linres.back() == '\r') linres.pop_back();
    //             if (!linres.empty()) listares.push_back(linres);
    //         }

    //         // // Armar el print 
    //         // archivo << "Exito en Encoding: ";
    //         for (const auto& e : G) {
    //             archivo << "{" << e.u << ", " << e.v << "} ";
    //         }
    //         archivo << std::endl;
    //         // archivo << "Con árboles: " << '\n';

    //         // // lista de árboles
    //         // for (const auto& lin: listares) {
    //         //     archivo << lin << '\n';
               
    //         // }
    //         // logro en pivote
            
    //         logro = true;

    //     }
    //     std::cout << "permutacion: " << p << '\n';
    //     p += 1;
    
    // } while (std::next_permutation( L0.begin(),  L0.end(), compareEdges) && p <= iterlimit);

    while (p <= iterlimit) {

        std::shuffle(L0.begin()+5, L0.end(), g);
        std::vector<Edge> G;
        G = L0;
        std::string Tlist = Pivot_check(G,n);


        // Esto es equivalente a éxito
        if(!Tlist.empty()){
            std::istringstream inpute(Tlist);
            std::vector<std::string> listares;
            std::string linres;

            while (getline(inpute, linres)) {
                if (!linres.empty() && linres.back() == '\r') linres.pop_back();
                if (!linres.empty()) listares.push_back(linres);
            }

            // // Armar el print 
            archivo << "Exito en Encoding: ";
            for (const auto& e : G) {
                archivo << "{" << e.u << ", " << e.v << "} ";
            }
            archivo << '\n';
            archivo << "Con árboles: " << '\n';

            // lista de árboles
            for (const auto& lin: listares) {
                archivo << lin << '\n';
               
            }
            archivo << std::endl;
            // logro en pivote
            
            logro = true;

        }
        std::cout << "permutacion: " << p << '\n';
        p += 1;

    }


    std::cout << "fin" ;
    if(logro){
        std::cout << "hubo pivote"; 
    }

    return 0;
}