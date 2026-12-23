#pragma once
#include <vector>
#include "graph.hpp"

// true si t1 -> t2 cambia exactamente una arista por otra
// y ambas aristas comparten un vértice.
bool esTransicionPivote(const std::vector<char>& t1, const std::vector<char>& t2,
                        const std::vector<Edge>& G);

// true si el recorrido completo desde T0 (con este encoding) es Gray pivote.
// Se detiene en la primera transición que no lo sea.
bool esRecorridoPivote(const std::vector<Edge>& G, int n, const std::vector<char>& T0);

// Lista de todos los árboles generadores de G.
std::vector<std::vector<char>> todosLosArboles(const std::vector<Edge>& G, int n);

// Todos los árboles iniciales T tales que el recorrido desde T es Gray pivote.
std::vector<std::vector<char>> arbolesInicialesPivote(const std::vector<Edge>& G, int n);
