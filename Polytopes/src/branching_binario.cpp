#include "branching_binario.hpp"
#include <numeric>
#include <algorithm>

void DSUSimple::reset() {
    std::iota(padre.begin(), padre.end(), 0);
    std::fill(tam.begin(), tam.end(), 1);
}

// Decide  min{ lambda_I(x, y) : y en X - x } <= alfa   con I = [lb, ub].
//
// Con las posiciones contadas desde 1, el lema minimiza w·y sobre los árboles y con:
//   i > alfa          y_i = x_i fijo   (P1: obligatorias, P0: prohibidas)
//   lb <= i <= alfa   w_i = -1 si x_i = 0,   w_i = +1 si x_i = 1
//   i < lb            w_i = 0
// y responde que sí si y solo si el mínimo es menor que w·x.
//
// Ese mínimo lo da un Kruskal en el orden: obligatorias, -1, 0, +1. No hace falta terminarlo:
//   - Si entra una arista de peso -1, el árbol difiere de x en [lb, alfa]: sí.
//   - Si no, el óptimo es menor que w·x solo si sobra alguna arista de peso +1, o sea,
//     si con las obligatorias y las de peso 0 se juntan más de n-1-k uniones,
//     donde k es la cantidad de aristas de peso +1.
//
// A diferencia de "¿la última diferencia está EXACTAMENTE en j?" (lo que pregunta la
// versión lineal), esta condición es monótona en alfa y permite búsqueda binaria.
bool BranchingBinario::existeHasta(const std::vector<char>& x, int lb, int alfa) {
    const std::vector<Edge>& E = *G;
    dsu.reset();

    // Obligatorias: aristas de x después de alfa (son parte de un árbol, no cierran ciclos)
    size_t obligatorias = 0;
    while (obligatorias < enArbol.size() && enArbol[obligatorias] >= alfa) {
        const Edge& e = E[enArbol[obligatorias++]];
        dsu.unite(e.u, e.v);
    }
    const int k = enArbol.size() - obligatorias; // aristas de peso +1

    // Peso -1
    for (int i = lb - 1; i < alfa; i++) {
        if (!x[i] && dsu.find(E[i].u) != dsu.find(E[i].v)) return true;
    }

    // Peso 0
    if (k == 0) return false; // no hay ninguna de peso +1 que pueda sobrar
    int uniones = obligatorias;
    for (int i = 0; i < lb - 1; i++) {
        if (dsu.unite(E[i].u, E[i].v) && ++uniones > n - 1 - k) return true;
    }
    return false;
}

int BranchingBinario::operator()(PilaIntervalos& pila, const std::vector<char>& x, int lb, int ub) {
    if (lb > ub) return 0;

    enArbol.clear();
    for (int i = (int)G->size() - 1; i >= lb - 1; i--) {
        if (x[i]) enArbol.push_back(i);
    }

    // Si ni siquiera con todo el intervalo existe, no hay beta
    if (!existeHasta(x, lb, ub)) return 0;

    // Invariante: existeHasta(hi) es verdadero y existeHasta(lo - 1) es falso
    int lo = lb, hi = ub;
    while (lo < hi) {
        int medio = lo + (hi - lo) / 2;
        if (existeHasta(x, lb, medio)) hi = medio;
        else                           lo = medio + 1;
    }
    pila.push({lb, ub, lo});
    return 1;
}
