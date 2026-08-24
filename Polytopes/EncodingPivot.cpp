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

using namespace std;


// Tengo que ocupar el permutador para crear el archivo
// luego leerlo y para cada iteración crear un kset y correr pivot.cpp sobre él 

int main() {

    
    int n = 4;
    string archivoEntrada = "Resultados/PermutacionesK4.txt"; // Archivo con las permutaciones
    string archivoSalida = "Resultados/ConfiguracionesPivoteK4.txt"; // Archivo de output 
    ifstream input(archivoEntrada);
    if (!input.is_open()) {
        cerr << "Error: " << archivoEntrada << "\n";
        return 1;
    }

    // Preparar para leer las lineas de las permutaciones
    vector<string> secuencias;
    string linea;

    while(getline(input, linea)) {
        if(!linea.empty() && linea.back() == '\r') linea.pop_back();
        if(!linea.empty()) secuencias.push_back(linea);
    }
    input.close();

    if (secuencias.size() < 2) {
        cerr << "⚠️ Se necesitan al menos 2 secuencias para validar una transición.\n";
        return 1;
    }


    // Iterar por cada permutación 
    bool logro = false;
    for (size_t i = 0; i < secuencias.size(); i++){


        std::vector<Edge> G;
        std::istringstream iss(secuencias[i]); 
        int u, v;

        // ahora tengo que crear el grafo
        while (iss >> u >> v) {
            G.push_back({u, v});
        }

        std::string Tlist = Pivot_check(G,n);


        // Esto es equivalente a éxito
        if(!Tlist.empty()){
            std::istringstream input(Tlist);
            std::vector<std::string> secuencias;
            std::string linea;

            while (getline(input, linea)) {
                if (!linea.empty() && linea.back() == '\r') linea.pop_back();
                if (!linea.empty()) secuencias.push_back(linea);
            }



        }







        // // En caso de exito quiero printear
        if(exito_check){

            std::cout << "Exito en encoding: ";

            for (const auto& e : G) {
                std::cout << "{" << e.u << ", " << e.v << "} ";
            }
            std::cout << "\n";

            logro = true;
        } else{

            //std::cout << "Encoding sin pivote" << "\n";
        }

    }

    std::cout << "fin" ;
    if(logro){
        std::cout << "hubo pivote"; 
    }


    return 0;
}