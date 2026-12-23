// Compara el rendimiento de las dos versiones de branching (lineal y binaria) sobre una colección fija de grafos
// completos y aleatorios (Erdős–Rényi con semilla fija, así que siempre son los mismos).
// Solo mide el recorrido: no escribe árboles ni cuenta la creación del grafo.
//
// Uso: rendimiento [--rep R] [--max K] [--salida ruta.csv]
//      --rep R     repeticiones por caso; se reporta la mediana (por defecto 3)
//      --max K     tope de árboles en los grafos grandes (por defecto 10000)
//      --salida    CSV de resultados (por defecto Resultados/rendimiento.csv)
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <string>
#include <vector>
#include "graph.hpp"
#include "algoritmo.hpp"
#include "branching_binario.hpp"

struct Caso {
    std::string grupo;
    int n;
    double p;         // 1 = grafo completo
    bool enumerarTodo; // true: todos los árboles; false: hasta --max
};

// Segundos que toma el recorrido. tope < 0: sin límite de árboles.
static double medir(const std::vector<Edge>& G, int n, const std::vector<char>& T0,
                    long long tope, const Ramificador& ramificar, long long& arboles) {
    long long vistos = 0;
    auto inicio = std::chrono::steady_clock::now();
    arboles = recorrerArboles(G, n, T0, [&](const std::vector<char>&) {
        return ++vistos != tope;
    }, ramificar);
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
}

static double mediana(std::vector<double> t) {
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];
}

int main(int argc, char** argv) {
    int rep = 3;
    long long tope = 10000;
    std::string salida = "Resultados/rendimiento.csv";
    for (int i = 1; i < argc; i++) {
        std::string op = argv[i];
        if (op == "--rep" && i + 1 < argc)         rep = std::max(1, std::stoi(argv[++i]));
        else if (op == "--max" && i + 1 < argc)    tope = std::max(1LL, std::stoll(argv[++i]));
        else if (op == "--salida" && i + 1 < argc) salida = argv[++i];
        else { std::cerr << "Uso: rendimiento [--rep R] [--max K] [--salida ruta.csv]\n"; return 1; }
    }

    // Para agregar o quitar grafos basta editar esta lista.
    const std::vector<Caso> casos = {
        // Completos pequeños: se listan todos los árboles
        {"completo", 6, 1, true}, {"completo", 7, 1, true},
        {"completo", 8, 1, true}, {"completo", 9, 1, true},
        // Completos grandes: hasta --max árboles
        {"completo", 50, 1, false}, {"completo", 100, 1, false},
        {"completo", 200, 1, false}, {"completo", 400, 1, false},
        // Aleatorios con n fijo: efecto de la cantidad de aristas
        {"er_densidad", 200, 0.1, false}, {"er_densidad", 200, 0.3, false},
        {"er_densidad", 200, 0.5, false}, {"er_densidad", 200, 0.9, false},
        // Aleatorios con p fijo: efecto del tamaño
        {"er_tamano", 100, 0.5, false}, {"er_tamano", 400, 0.5, false},
        {"er_tamano", 800, 0.5, false},
    };
    const unsigned SEMILLA = 12345;

    asegurarCarpeta(salida);
    std::ofstream csv(salida);
    if (!csv.is_open()) { std::cerr << "No se pudo abrir " << salida << "\n"; return 1; }
    csv << "grupo,n,p,m,arboles,seg_lineal,seg_binario,us_arbol_lineal,us_arbol_binario,aceleracion\n";

    std::cout << std::left << std::setw(13) << "grupo" << std::right
              << std::setw(6) << "n" << std::setw(6) << "p" << std::setw(9) << "m"
              << std::setw(10) << "arboles" 
              << std::setw(12) << "seg lineal" << std::setw(12) << "seg binario"
              << std::setw(12) << "us lineal" << std::setw(12) << "us binario"
              << std::setw(10) << "mejora" << "\n";

    for (const Caso& c : casos) {
        std::vector<Edge> G = c.p >= 1 ? makeCompleteGraph(c.n) : genErdosRenyi(c.n, c.p, SEMILLA);
        std::vector<char> T0 = arbolInicial(G, c.n);
        if (T0.empty()) { std::cout << c.grupo << " n=" << c.n << " p=" << c.p << ": no conexo, se omite\n"; continue; }

        // Se alternan las dos versiones para que cualquier variación de la máquina afecte a ambas
        std::vector<double> tLineal, tBinario;
        long long arboles = 0;
        for (int r = 0; r < rep; r++) {
            tLineal.push_back(medir(G, c.n, T0, c.enumerarTodo ? -1 : tope, {}, arboles));
            tBinario.push_back(medir(G, c.n, T0, c.enumerarTodo ? -1 : tope, BranchingBinario(G, c.n), arboles));
        }
        double lineal = mediana(tLineal), binario = mediana(tBinario);
        double usLineal = lineal * 1e6 / arboles, usBinario = binario * 1e6 / arboles;

        std::cout << std::left << std::setw(13) << c.grupo << std::right << std::defaultfloat
                  << std::setw(6) << c.n << std::setw(6) << c.p << std::setw(9) << G.size()
                  << std::setw(10) << arboles << std::fixed << std::setprecision(4)
                  << std::setw(12) << lineal << std::setw(12) << binario << std::setprecision(3)
                  << std::setw(12) << usLineal << std::setw(12) << usBinario << std::setprecision(2)
                  << std::setw(9) << lineal / binario << "x" << std::endl;
        csv << std::defaultfloat << std::setprecision(6)
            << c.grupo << ',' << c.n << ',' << c.p << ',' << G.size() << ',' << arboles << ','
            << lineal << ',' << binario << ',' << usLineal << ',' << usBinario << ','
            << lineal / binario << '\n';
    }
    std::cout << "Resultado en " << salida << "\n";
    return 0;
}
