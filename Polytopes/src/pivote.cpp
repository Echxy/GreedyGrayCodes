#include "pivote.hpp"
#include "algoritmo.hpp"

bool esTransicionPivote(const std::vector<char>& t1, const std::vector<char>& t2,
                        const std::vector<Edge>& G) {
    int diferencias = 0, sale = -1, entra = -1;
    for (size_t i = 0; i < t1.size(); ++i) {
        if (t1[i] != t2[i]) {
            if (++diferencias > 2) return false;
            if (t1[i]) sale = i; else entra = i;
        }
    }
    if (diferencias != 2 || sale == -1 || entra == -1) return false;
    const Edge& a = G[sale];
    const Edge& b = G[entra];
    return a.u == b.u || a.u == b.v || a.v == b.u || a.v == b.v;
}

bool esRecorridoPivote(const std::vector<Edge>& G, int n, const std::vector<char>& T0) {
    bool exito = true;
    std::vector<char> anterior;
    recorrerArboles(G, n, T0, [&](const std::vector<char>& T) {
        if (!anterior.empty() && !esTransicionPivote(anterior, T, G)) {
            exito = false;
            return false; // cortar el recorrido
        }
        anterior = T;
        return true;
    });
    return exito;
}

std::vector<std::vector<char>> todosLosArboles(const std::vector<Edge>& G, int n) {
    std::vector<std::vector<char>> lista;
    std::vector<char> T0 = arbolInicial(G, n);
    if (T0.empty()) return lista;
    recorrerArboles(G, n, T0, [&](const std::vector<char>& T) {
        lista.push_back(T);
        return true;
    });
    return lista;
}

std::vector<std::vector<char>> arbolesInicialesPivote(const std::vector<Edge>& G, int n) {
    std::vector<std::vector<char>> ganadores;
    for (const auto& T : todosLosArboles(G, n)) {
        if (esRecorridoPivote(G, n, T)) ganadores.push_back(T);
    }
    return ganadores;
}
