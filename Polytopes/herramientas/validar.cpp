// Valida una lista de árboles generada por main.
//
// Uso: validar [grafo.txt] [arboles.txt]
//      (por defecto Resultados/grafo.txt y Resultados/arboles.txt)
//
// Revisa:
//   1. Cada línea tiene m bits y es un árbol generador.
//   2. No hay árboles repetidos (8 bytes de memoria por árbol).
//   3. La cantidad coincide con el teorema de Kirchhoff.
//   4. Cada par consecutivo difiere en exactamente 2 bits (código Gray).
//   5. Informa cuántas transiciones son pivote (las 2 aristas comparten vértice).
// Código de salida: 0 si 1–4 se cumplen, 1 si no.
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cstdint>
#include <functional>
#include "graph.hpp"
#include "math_utils.hpp"
#include "pivote.hpp"

int main(int argc, char** argv) {
    std::string rutaGrafo   = argc > 1 ? argv[1] : "Resultados/grafo.txt";
    std::string rutaArboles = argc > 2 ? argv[2] : "Resultados/arboles.txt";

    int n;
    std::vector<Edge> G;
    if (!leerGrafo(rutaGrafo, n, G)) { std::cerr << "No se pudo leer " << rutaGrafo << "\n"; return 1; }
    std::ifstream entrada(rutaArboles);
    if (!entrada.is_open()) { std::cerr << "No se pudo abrir " << rutaArboles << "\n"; return 1; }

    DSU dsu(n);
    // Para detectar repetidos se guarda una clave de 8 bytes por árbol y al final se ordena.
    // Si m <= 64 la clave son los bits empaquetados (exacto); si no, un hash de 64 bits.
    const bool exacto = G.size() <= 64;
    std::vector<uint64_t> claves;
    std::string linea;
    std::vector<char> anterior, actual;
    long long total = 0, noArbol = 0, repetidos = 0, noGray = 0, pivote = 0, transiciones = 0;

    while (std::getline(entrada, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        total++;
        actual = textoABits(linea);

        if (actual.size() != G.size() || !isSpanningTree(n, G, actual, dsu)) {
            if (noArbol++ < 5) std::cout << "  Linea " << total << " no es arbol generador\n";
        }
        if (exacto) {
            uint64_t clave = 0;
            for (size_t i = 0; i < actual.size(); i++) if (actual[i]) clave |= (1ULL << i);
            claves.push_back(clave);
        } else {
            claves.push_back(std::hash<std::string>{}(linea));
        }
        if (!anterior.empty() && anterior.size() == actual.size()) {
            transiciones++;
            if (!GreyCodeCheck(anterior, actual)) {
                if (noGray++ < 5) std::cout << "  Lineas " << total - 1 << "->" << total << " no difieren en 2 bits\n";
            } else if (esTransicionPivote(anterior, actual, G)) {
                pivote++;
            }
        }
        anterior.swap(actual);
    }

    std::sort(claves.begin(), claves.end());
    for (size_t i = 1; i < claves.size(); i++) if (claves[i] == claves[i - 1]) repetidos++;

    long long kirchhoff = countSpanningTrees(n, G);
    bool ok = noArbol == 0 && repetidos == 0 && noGray == 0 && total == kirchhoff;

    std::cout << "Grafo: n=" << n << " m=" << G.size() << "\n";
    std::cout << "Arboles en archivo:     " << total << "\n";
    std::cout << "Arboles segun Kirchhoff: " << kirchhoff
              << (total == kirchhoff ? "  (coincide)" : "  (NO coincide)") << "\n";
    std::cout << "No son arbol:           " << noArbol << "\n";
    std::cout << "Repetidos:              " << repetidos
              << (exacto ? "" : "  (por hash: un repetido podria ser colision)") << "\n";
    std::cout << "Transiciones no Gray:   " << noGray << " de " << transiciones << "\n";
    std::cout << "Transiciones pivote:    " << pivote << " de " << transiciones
              << (pivote == transiciones ? "  (es Gray PIVOTE)" : "") << "\n";
    std::cout << (ok ? "VALIDO: lista completa de arboles en codigo Gray.\n"
                     : "INVALIDO.\n");
    return ok ? 0 : 1;
}
