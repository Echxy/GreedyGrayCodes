// Experimento 1: con el encoding FIJO, ¿qué árboles iniciales T dan un recorrido Gray pivote?
// Prueba los |T(G)| árboles como punto de partida.
//
// Uso: arboles_iniciales (completo N | er N p | archivo ruta) [salida.txt]
//      salida por defecto: Resultados/experimentos/arboles_iniciales.txt
#include <iostream>
#include <fstream>
#include "graph.hpp"
#include "pivote.hpp"

int main(int argc, char** argv) {
    int n;
    std::vector<Edge> G;
    int usados = grafoDesdeArgumentos(argc, argv, 1, n, G);
    if (usados == 0) {
        std::cerr << "Uso: arboles_iniciales (completo N | er N p | archivo ruta) [salida.txt]\n";
        return 1;
    }
    std::string salida = (1 + usados < argc) ? argv[1 + usados]
                                             : "Resultados/experimentos/arboles_iniciales.txt";

    auto arboles = todosLosArboles(G, n);
    std::cout << "Arboles generadores: " << arboles.size() << "\n";

    asegurarCarpeta(salida);
    std::ofstream archivo(salida);
    archivo << "Encoding: ";
    for (const Edge& e : G) archivo << "{" << e.u << ", " << e.v << "} ";
    archivo << "\nArboles iniciales con recorrido pivote:\n";

    long long ganadores = 0;
    for (const auto& T : arboles) {
        if (esRecorridoPivote(G, n, T)) {
            archivo << bitsATexto(T) << '\n';
            ganadores++;
        }
    }
    std::cout << "Arboles iniciales con recorrido pivote: " << ganadores
              << " de " << arboles.size() << "\n";
    std::cout << "Resultado en " << salida << "\n";
    return 0;
}
