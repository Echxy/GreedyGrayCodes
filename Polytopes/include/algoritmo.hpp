#pragma once
#include <vector>
#include <functional>
#include "graph.hpp"

// Árbol inicial por defecto: Kruskal con todas las aristas en peso 0
// (el primer árbol en orden lexicográfico del encoding).
// Si el grafo no es conexo devuelve un vector vacío.
std::vector<char> arbolInicial(const std::vector<Edge>& G, int n);

// Recorre TODOS los árboles generadores de G como código Gray, partiendo de T0.
// Llama a visitar(arbol) con cada árbol (T0 incluido), en orden.
// Si visitar devuelve false, el recorrido se detiene.
// Devuelve la cantidad de árboles visitados.
long long recorrerArboles(const std::vector<Edge>& G, int n, std::vector<char> T0,
                          const std::function<bool(const std::vector<char>&)>& visitar);
