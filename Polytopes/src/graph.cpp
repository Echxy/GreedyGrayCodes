#include "graph.hpp"
#include <numeric> // para el std::iota
#include <random>
#include <iostream>
#include <algorithm> // para std::count


// Union Find
DSU::DSU(int n) {
    parent.resize(n);
    rank.resize(n);
    reset(); // init
}

int DSU::find(int i) {
    if (parent[i] == i) return i;
    return parent[i] = find(parent[i]);
}

bool DSU::unite(int i, int j) {
    int root_i = find(i);
    int root_j = find(j);

    if (root_i != root_j) {
        if (rank[root_i] < rank[root_j]) {
            parent[root_i] = root_j;
        } else if (rank[root_i] > rank[root_j]) {
            parent[root_j] = root_i;
        } else {
            parent[root_j] = root_i;
            rank[root_i]++;
        }
        return true; 
    }
    return false; 
}

void DSU::reset() {
    std::iota(parent.begin(), parent.end(), 0);
    std::fill(rank.begin(), rank.end(), 0);
}


// Creación del grafo completo y entrega su edgelist
std::vector<Edge> makeCompleteGraph(int n) {
    std::vector<Edge> edges;
    int id = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            edges.push_back({id++, i, j, 0});
        }
    }
    return edges;
}

// Creación del grafo aleatorio y entrega su edgelist
std::vector<Edge> genErdosRenyi(int num_nodes, double proba) {
    std::vector<Edge> edgelist;
    int edgeId = 0;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> probDist(0.0, 1.0);

    for (int u = 0; u < num_nodes; u++) {
        for (int v = u + 1; v < num_nodes; v++) {
            if (probDist(gen) <= proba) {
                edgelist.push_back({edgeId++, u, v, 0});
            }
        }
    }
    return edgelist;
}


// Función de Kruskal usando Bucket Sort
// Función Kruskal restringida que retorna un vector vacío si toca una arista positiva

// CASO BORDE RARO
// SI HAY MUCHAS ARISTAS DE PESO NEGATIVO Y KRUSKAL TERMINA CON SOLO NEGATIVAS ES UN ERROR 
// ESTO solo puede pasar si: el grafo es el mismo o si se impuso más de las aristas necesarias.



// // Realización del Kruskal Optimizado
std::vector<Edge> bucketKruskalRestricted(int num_nodes, const std::vector<Edge>& edgeList, DSU& dsu) {
    
    std::vector<std::vector<Edge>> buckets(4);
    // Buckets para pesos -2, -1, 0, 1 (índices 0, 1, 2, 3 respectivamente)
    for (const auto& edge : edgeList) {
        if (edge.weight >= -2 && edge.weight <= 1) {
            buckets[edge.weight + 2].push_back(edge);
        }
    }

    if (buckets[0].size() > static_cast<size_t>(num_nodes - 1)) {
        // caso borde de un mal arbol (muchos 1s)
        return {}; 
    }

    //DSU dsu(num_nodes);
    dsu.reset(); // reset
    std::vector<Edge> mst;
    mst.reserve(num_nodes-1);

    // insta mete los peso -2 (los obligatorios)
    for (const auto& edge : buckets[0]) {
        if (dsu.unite(edge.u, edge.v)) {
            mst.push_back(edge);
        } else {
            // rechazar un obligatorio esta prohibido
            return {}; 
        }
    }

    // Veo el resto de los pesos
    for (int current_weight = -1; current_weight <= 1; ++current_weight) {
        int bucket_index = current_weight + 2; 
        for (const auto& edge : buckets[bucket_index]) {
            if (dsu.unite(edge.u, edge.v)) {
                // Troleo de agregar un peso prohibido
                if (current_weight > 0) return {}; 
                mst.push_back(edge);
            }
        }
    }
    return mst;
}



// Kruskal distinto, solo busca Si es que podría existir el arbol, pero no lo consigue
bool hasRestrictedSpanningTree(int num_nodes, const std::vector<Edge>& edgeList, DSU& dsu) {

    dsu.reset();
    int edges_added = 0;

    // Fase de los pesos -2
    int count_minus_2 = 0;
    for (const auto& edge : edgeList) {
        if (edge.weight == -2) {
            count_minus_2++;
            // Si las aristas obligatorias forman un ciclo entre sí, es imposible formar el árbol
            if (!dsu.unite(edge.u, edge.v)) return false; 
            edges_added++;
        }
    }

    // Chequeos de sanidad instantáneos
    if (count_minus_2 > num_nodes - 1) return false; // mal arbol
    if (edges_added == num_nodes - 1) return true; // trivial

    // Fase de los pesos -1
    for (const auto& edge : edgeList) {
        if (edge.weight == -1) {
            if (dsu.unite(edge.u, edge.v)) {
                edges_added++;
                if (edges_added == num_nodes - 1) return true; // Early exit salvador
            }
        }
    }

    // Fase de pesos 0
    for (const auto& edge : edgeList) {
        if (edge.weight == 0) {
            if (dsu.unite(edge.u, edge.v)) {
                edges_added++;
                if (edges_added == num_nodes - 1) return true; // Early exit salvador
            }
        }
    }

    // Fase de aristas prohibidas
    for (const auto& edge : edgeList) {
        if (edge.weight == 1) {
            if (dsu.unite(edge.u, edge.v)) {
                return false; 
            }
        }
    }
    return edges_added == num_nodes - 1;
}

// Conseguir vector indicatriz, se usa booleano ya que es dinámico (para los grafos aleatorios)
std::vector<bool> getIndicatorVector(int total_edges, const std::vector<Edge>& subset) {
    
    // init de puros 0s
    std::vector<bool> indicator(total_edges, false);
    
    // recorre
    for (const auto& edge : subset) {
        // set a 1 a medida que se lee el arbol
        if (edge.index >= 0 && edge.index < total_edges) {
            indicator[edge.index] = true; 
        } else {
            std::cerr << "Advertencia: Índice de arista (" << edge.index << ") fuera de rango.\n";
        }
    }
    return indicator;
}

// Checkeador de que es spanning tree
bool isSpanningTree(int num_nodes, const std::vector<Edge>& fullEdgeList, const std::vector<bool>& indicator, DSU& dsu) {
    // std::count cuenta los 'true' en el vector dinámico
    // Check de conteo de aristas
    if (std::count(indicator.begin(), indicator.end(), true) != (num_nodes - 1)) {
        return false;
    }

    // check por union find
    dsu.reset();
    //DSU dsu(num_nodes);
    for (size_t i = 0; i < indicator.size(); ++i) {
        if (indicator[i]) {
            const Edge& current_edge = fullEdgeList[i];
            if (!dsu.unite(current_edge.u, current_edge.v)) {
                return false; 
            }
        }
    }   
    return true;
}



