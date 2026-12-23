#pragma once
#include <vector>
#include "graph.hpp"
#include "algoritmo.hpp"

// Union-find clásico: compresión de caminos y unión por tamaño, SIN rollback.
// Se reinicia completo en cada consulta (O(n)).
struct DSUSimple {
    std::vector<int> padre, tam;

    explicit DSUSimple(int n) : padre(n), tam(n) { reset(); }
    void reset();

    int find(int i) {
        while (padre[i] != i) {
            padre[i] = padre[padre[i]]; // compresión (path halving)
            i = padre[i];
        }
        return i;
    }

    bool unite(int i, int j) {
        i = find(i);
        j = find(j);
        if (i == j) return false;
        if (tam[i] < tam[j]) std::swap(i, j);
        padre[j] = i;
        tam[i] += tam[j];
        return true;
    }
};

// Versión alternativa de branching con búsqueda binaria.
// Basada en el Lema 24 de "Traversing combinatorial 0/1-polytopes via optimization",
// con c = 0 porque aquí se listan todos los árboles (X_c = X y w' = w).
//
// Encuentra el mismo beta que branching(), así que la lista de árboles es idéntica.
// Se usa como último argumento de recorrerArboles:
//     recorrerArboles(G, n, T0, visitar, BranchingBinario(G, n));
class BranchingBinario {
public:
    BranchingBinario(const std::vector<Edge>& G, int n) : G(&G), n(n), dsu(n) {}

    // Apila (lb, ub, beta) y devuelve 1 si existe beta en [lb, ub]; si no, devuelve 0.
    int operator()(PilaIntervalos& pila, const std::vector<char>& x, int lb, int ub);

private:
    // ¿Existe un árbol y != x cuya última diferencia con x esté en [lb, alfa]?
    bool existeHasta(const std::vector<char>& x, int lb, int alfa);

    const std::vector<Edge>* G;
    int n;
    DSUSimple dsu;
    std::vector<int> enArbol; // aristas de x con índice >= lb-1, de mayor a menor
};
