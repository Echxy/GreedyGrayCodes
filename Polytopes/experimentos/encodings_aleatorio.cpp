// Experimento 3: muestreo ALEATORIO de encodings para K_N cuando m! es inviable (K6 en adelante).
// Deja fijas las primeras 'fijas' aristas (por defecto la estrella del último vértice,
// N-1 aristas) y baraja el resto en cada muestra.
//
// Uso: encodings_aleatorio N muestras [fijas] [semilla]
//      salida: Resultados/experimentos/encodings_aleatorio_K<N>.txt
#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>
#include <string>
#include "graph.hpp"
#include "pivote.hpp"

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Uso: encodings_aleatorio N muestras [fijas] [semilla]\n";
        return 1;
    }
    int n = std::stoi(argv[1]);
    long long muestras = std::stoll(argv[2]);
    int fijas = argc > 3 ? std::stoi(argv[3]) : n - 1;
    unsigned semilla = argc > 4 ? std::stoul(argv[4]) : std::random_device{}();

    // Orden: primero las aristas del vértice N-1, luego las de N-2, etc.
    std::vector<Edge> L0 = makeCompleteGraph(n);
    std::sort(L0.begin(), L0.end(), [](const Edge& a, const Edge& b) {
        return a.v != b.v ? a.v > b.v : a.u > b.u;
    });

    std::string salida = "Resultados/experimentos/encodings_aleatorio_K" + std::to_string(n) + ".txt";
    asegurarCarpeta(salida);
    std::ofstream archivo(salida);
    archivo << "Semilla: " << semilla << "  Aristas fijas: " << fijas << "\n\n";

    std::mt19937 rng(semilla);
    long long exitos = 0;
    for (long long p = 0; p < muestras; p++) {
        std::shuffle(L0.begin() + fijas, L0.end(), rng);
        auto ganadores = arbolesInicialesPivote(L0, n);
        if (!ganadores.empty()) {
            exitos++;
            archivo << "Exito en Encoding: ";
            for (const Edge& e : L0) archivo << "{" << e.u << ", " << e.v << "} ";
            archivo << "\nCon arboles:\n";
            for (const auto& T : ganadores) archivo << bitsATexto(T) << '\n';
            archivo << '\n';
        }
        std::cout << "muestra " << p + 1 << "/" << muestras << "  exitos: " << exitos << '\n';
    }
    std::cout << "Semilla: " << semilla << "\n";
    std::cout << "Encodings con algun T pivote: " << exitos << " de " << muestras << "\n";
    std::cout << "Resultado en " << salida << "\n";
    return 0;
}
