#pragma once
#include <vector>
#include <functional>
#include <stack>
#include <tuple>
#include "graph.hpp"

// Pila de intervalos (lower_bound, upper_bound, beta) que simula la recursión
using PilaIntervalos = std::stack<std::tuple<int, int, int>>;

// Paso de ramificación: recibe (pila, árbol actual, lower_bound, upper_bound), busca el
// menor beta posible y, si existe, apila (lower_bound, upper_bound, beta).
using Ramificador = std::function<int(PilaIntervalos&, const std::vector<char>&, int, int)>;

// Árbol inicial por defecto: Kruskal con todas las aristas en peso 0
// (el primer árbol en orden lexicográfico del encoding).
// Si el grafo no es conexo devuelve un vector vacío.
std::vector<char> arbolInicial(const std::vector<Edge>& G, int n);

// Recorre TODOS los árboles generadores de G como código Gray, partiendo de T0.
// Llama a visitar(arbol) con cada árbol (T0 incluido), en orden.
// Si visitar devuelve false, el recorrido se detiene.
// Devuelve la cantidad de árboles visitados.
// 'ramificar' permite cambiar el paso de ramificación (ver branching_binario.hpp);
// si no se entrega, se usa branching(), la versión lineal.
long long recorrerArboles(const std::vector<Edge>& G, int n, std::vector<char> T0,
                          const std::function<bool(const std::vector<char>&)>& visitar,
                          const Ramificador& ramificar = {});
