// Mide UNA corrida del algoritmo: tiempo y memoria. Nunca guarda la lista de árboles.
// Normalmente no se usa a mano: lo llama herramientas/comparar.py.
//
// Uso: medir (lineal|binario) (completo N | er N p SEMILLA | archivo ruta) K1,K2,...
//
// K1,K2,... son cantidades de árboles en orden creciente. Se hace un solo recorrido y, al
// llegar a cada cantidad, se imprime una línea CSV:
//   n,m,arboles,segundos,bytes_algoritmo,bytes_grafo
//
// segundos         tiempo acumulado desde el inicio del recorrido
// bytes_algoritmo  máximo de memoria dinámica viva pedida por el algoritmo hasta ese punto
//                  (union-find, listas de pesos, pila, árbol actual), sin contar el grafo
// bytes_grafo      lista de aristas; es la misma para las dos versiones
#include <iostream>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <new>
#include <string>
#include <vector>
#include "graph.hpp"
#include "algoritmo.hpp"
#include "branching_binario.hpp"

// ---- Contador de memoria: se reemplazan new y delete para sumar los bytes vivos ----
// Es exacto, da lo mismo en cada corrida y funciona igual en Linux y Windows.
static size_t memoriaActual = 0, memoriaMaxima = 0;
static const size_t CABECERA = 16; // guarda el tamaño y mantiene la alineación

void* operator new(size_t bytes) {
    char* p = static_cast<char*>(std::malloc(bytes + CABECERA));
    if (!p) throw std::bad_alloc();
    *reinterpret_cast<size_t*>(p) = bytes;
    memoriaActual += bytes;
    if (memoriaActual > memoriaMaxima) memoriaMaxima = memoriaActual;
    return p + CABECERA;
}
void operator delete(void* p) noexcept {
    if (!p) return;
    char* base = static_cast<char*>(p) - CABECERA;
    memoriaActual -= *reinterpret_cast<size_t*>(base);
    std::free(base);
}
void* operator new[](size_t bytes) { return operator new(bytes); }
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete(void* p, size_t) noexcept { operator delete(p); }
void operator delete[](void* p, size_t) noexcept { operator delete(p); }

int main(int argc, char** argv) {
    const std::string uso =
        "Uso: medir (lineal|binario) (completo N | er N p SEMILLA | archivo ruta) K1,K2,...\n";
    if (argc < 5) { std::cerr << uso; return 1; }

    const std::string version = argv[1], tipo = argv[2];
    if (version != "lineal" && version != "binario") { std::cerr << uso; return 1; }

    int n, siguiente;
    std::vector<Edge> G;
    if (tipo == "er") {
        if (argc < 7) { std::cerr << uso; return 1; }
        n = std::stoi(argv[3]);
        G = genErdosRenyi(n, std::stod(argv[4]), std::stoul(argv[5]));
        siguiente = 6;
    } else {
        int usados = grafoDesdeArgumentos(argc, argv, 2, n, G);
        if (usados == 0 || 2 + usados >= argc) { std::cerr << uso; return 1; }
        siguiente = 2 + usados;
    }
    G.shrink_to_fit();

    std::vector<long long> hitos;
    std::stringstream lista(argv[siguiente]);
    for (std::string k; std::getline(lista, k, ',');) hitos.push_back(std::stoll(k));
    if (hitos.empty() || hitos[0] < 1 || !std::is_sorted(hitos.begin(), hitos.end())) {
        std::cerr << "Las cantidades de arboles deben ser positivas y crecientes.\n";
        return 1;
    }

    const std::vector<char> T0 = arbolInicial(G, n);
    if (T0.empty()) { std::cerr << "El grafo no es conexo.\n"; return 2; }

    struct Medida { double segundos; size_t bytes; };
    std::vector<Medida> medidas;
    medidas.reserve(hitos.size()); // para no pedir memoria mientras se mide

    long long vistos = 0;
    memoriaMaxima = memoriaActual;
    const size_t base = memoriaActual;
    const auto inicio = std::chrono::steady_clock::now();

    auto visitar = [&](const std::vector<char>&) {
        if (++vistos < hitos[medidas.size()]) return true;
        double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
        medidas.push_back({s, memoriaMaxima - base});
        return medidas.size() < hitos.size();
    };
    if (version == "binario") recorrerArboles(G, n, T0, visitar, BranchingBinario(G, n));
    else                      recorrerArboles(G, n, T0, visitar);

    for (size_t i = 0; i < medidas.size(); i++) {
        std::cout << n << ',' << G.size() << ',' << hitos[i] << ',' << medidas[i].segundos << ','
                  << medidas[i].bytes << ',' << G.capacity() * sizeof(Edge) << '\n';
    }
    if (medidas.size() < hitos.size()) {
        std::cerr << "El grafo solo tiene " << vistos << " arboles.\n";
        return 3;
    }
    return 0;
}
