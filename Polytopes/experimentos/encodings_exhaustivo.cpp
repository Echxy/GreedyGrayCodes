// Experimento 2: prueba TODOS los encodings (permutaciones de las aristas) y,
// para cada uno, todos los árboles iniciales. Reporta los pares (encoding, T)
// que dan un recorrido Gray pivote.
// Costo: m! * |T(G)| recorridos. Viable para K4 (720) y K5 (3.6 millones), no para K6.
//
// Uso: encodings_exhaustivo (completo N | archivo ruta) [limite_permutaciones]
//      salida: Resultados/experimentos/encodings_exhaustivo_n<N>_m<M>.txt
#include <iostream>
#include <fstream>
#include <algorithm>
#include <unordered_set>
#include <string>
#include "graph.hpp"
#include "pivote.hpp"

int main(int argc, char** argv) {
    int n;
    std::vector<Edge> L0;
    int usados = grafoDesdeArgumentos(argc, argv, 1, n, L0);
    if (usados == 0) {
        std::cerr << "Uso: encodings_exhaustivo (completo N | archivo ruta) [limite_permutaciones]\n";
        return 1;
    }
    long long limite = (1 + usados < argc) ? std::stoll(argv[1 + usados]) : -1;

    auto menor = [](const Edge& a, const Edge& b) {
        return a.u != b.u ? a.u < b.u : a.v < b.v;
    };
    std::sort(L0.begin(), L0.end(), menor); // next_permutation parte desde el orden mínimo

    std::string salida = "Resultados/experimentos/encodings_exhaustivo_n" + std::to_string(n)
                       + "_m" + std::to_string(L0.size()) + ".txt";
    asegurarCarpeta(salida);
    std::ofstream archivo(salida);

    long long permutaciones = 0, encodingsExito = 0, paresExito = 0;
    std::unordered_set<std::string> arbolesDistintos;

    do {
        auto ganadores = arbolesInicialesPivote(L0, n);
        if (!ganadores.empty()) {
            encodingsExito++;
            paresExito += ganadores.size();
            archivo << "Exito en Encoding: ";
            for (const Edge& e : L0) archivo << "{" << e.u << ", " << e.v << "} ";
            archivo << "\nCon arboles:\n";
            for (const auto& T : ganadores) {
                std::string s = bitsATexto(T);
                archivo << s << '\n';
                arbolesDistintos.insert(s);
            }
            archivo << '\n';
        }
        permutaciones++;
        if (permutaciones % 10000 == 0) std::cout << "permutaciones: " << permutaciones << '\n';
    } while (std::next_permutation(L0.begin(), L0.end(), menor) &&
             (limite < 0 || permutaciones < limite));

    std::cout << "Permutaciones probadas:            " << permutaciones << "\n";
    std::cout << "Encodings con algun T pivote:      " << encodingsExito << "\n";
    std::cout << "Pares (encoding, T) pivote:        " << paresExito << "\n";
    std::cout << "Arboles iniciales distintos:       " << arbolesDistintos.size() << "\n";
    std::cout << "Resultado en " << salida << "\n";
    return 0;
}
