#include "algoritmo.hpp"
#include "branching.hpp"

std::vector<char> arbolInicial(const std::vector<Edge>& G, int n) {
    DSU dsu(n);
    std::vector<int> wminus2, wminus1, w0, mst;
    for (int i = 0; i < (int)G.size(); i++) w0.push_back(i);
    bucketKruskalRestricted(n, G, mst, dsu, wminus2, wminus1, w0);
    if ((int)mst.size() != n - 1) return {};
    std::vector<char> T;
    getIndicatorVector(G.size(), mst, T);
    return T;
}

long long recorrerArboles(const std::vector<Edge>& G, int n, std::vector<char> bitstring,
                          const std::function<bool(const std::vector<char>&)>& visitar,
                          const Ramificador& ramificar) {

    const int total_edges = G.size();
    DSU dsu(n);
    std::vector<int> wminus2, wminus1, w0, ww, mst;
    mst.reserve(n - 1);

    long long conteo = 1;
    if (!visitar(bitstring)) return conteo;

    PilaIntervalos pila;
    auto paso = [&](int lb, int ub) {
        if (ramificar) ramificar(pila, bitstring, lb, ub);
        else           branching(pila, G, bitstring, lb, ub, n, dsu, ww);
    };
    paso(1, total_edges);

    while (!pila.empty()) {
        auto [lb, ub, beta] = pila.top();
        pila.pop();

        // Pesos: antes de beta-1 -> -1 si está en el árbol, 0 si no.
        //        beta-1          -> se invierte (si no estaba, obligatoria).
        //        desde beta      -> las del árbol obligatorias, el resto prohibidas.
        wminus2.clear(); wminus1.clear(); w0.clear();
        for (int k = 0; k < beta - 1; k++) {
            if (bitstring[k]) wminus1.push_back(k);
            else              w0.push_back(k);
        }
        if (!bitstring[beta - 1]) wminus2.push_back(beta - 1);
        for (int k = beta; k < total_edges; k++) {
            if (bitstring[k]) wminus2.push_back(k);
        }

        bucketKruskalRestricted(n, G, mst, dsu, wminus2, wminus1, w0);
        getIndicatorVector(total_edges, mst, bitstring);

        conteo++;
        if (!visitar(bitstring)) return conteo;

        paso(beta + 1, ub);
        paso(1, beta - 1);
    }
    return conteo;
}
