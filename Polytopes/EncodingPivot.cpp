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

#include <unordered_set>


using namespace std;


// Tengo que ocupar el permutador para crear el archivo
// luego leerlo y para cada iteración crear un kset y correr pivot.cpp sobre él 

int main() {

    int n = 6;
    int iterlimit = 100000000; // limite de iteraciones
    //std::vector<Edge> L0 = makeCompleteGraph(n); // vector inicial 

    std::vector<Edge> L0 = { {0,1},{0,2},{0,3},{1,2},{1,3},{2,3}
    ,{0,4},{0,5}}; // K4 más dos hojas

    // Función para ordenar permutaciones
    auto compareEdges = [](const Edge& a, const Edge& b){
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    };

    std::sort(L0.begin(), L0.end(), compareEdges);

    string archivoSalida = "Resultados/ConfiguracionesPivoteK4G2.txt"; // Archivo de output 
    std::ofstream archivo(archivoSalida);
    
    std::unordered_set<std::string> combinaciones;

    // Iterar por cada permutación 
    bool logro = false;
    int p = 0;
    do{ 
   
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

            // Armar el print 
            archivo << "Exito en Encoding: ";
            for (const auto& e : G) {
                archivo << "{" << e.u << ", " << e.v << "} ";
            }
            archivo << "\n";
            archivo << "Con árboles: " << '\n';

            // // lista de árboles
            for (const auto& lin: listares) {
                archivo << lin << '\n';
                combinaciones.insert(lin);
            }
            // logro en pivote
            archivo << std::endl;
            logro = true;

        }
        std::cout << "permutacion: " << p << '\n';
        p += 1;
    
    } while (std::next_permutation( L0.begin(),  L0.end(), compareEdges) && p <= iterlimit);

    std::cout << "fin" ;
    if(logro){
        std::cout << "hubo pivote"; 
    }

    std::cout << "Cantidad de combi: " << combinaciones.size();

    return 0;
}