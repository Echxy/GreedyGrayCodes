#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <string>
#include <random>

// Estructura del Edgelist
struct Edge {
    int u,v;
};

struct DSU {
    // Punteros crudos para máxima velocidad
    int* parent;
    int* rank;

    struct Cambio {
        int hijo;            
        int raiz_padre;      
        bool rango_aumentado;
    };
    
    Cambio* historial;
    int hist_size; // Tope de la pila manual

    // --- Declaraciones de funciones (Definidas en dsu.cpp) ---
    DSU(int n);
    ~DSU();
    void reset(int n);

    // --- Funciones Inline (Definidas aquí para garantizar Inlining) ---
    
    inline int find(int i) {
        while (i != parent[i]) {
            i = parent[i];
        }
        return i;
    }

    inline bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);

        if (root_i != root_j) {
            // Union by rank
            if (rank[root_i] > rank[root_j]) {
                std::swap(root_i, root_j);
            }

            bool aumento = (rank[root_i] == rank[root_j]);
            
            // Inserción en arreglo crudo O(1) puro
            historial[hist_size++] = {root_i, root_j, aumento};

            parent[root_i] = root_j;
            if (aumento) rank[root_j]++;
            
            return true; 
        }
        return false; 
    }

    inline void rollback(int cantidad) {
        while (cantidad > 0 && hist_size > 0) {
            // Extracción (Pop) en arreglo crudo O(1) puro
            Cambio& c = historial[--hist_size];

            parent[c.hijo] = c.hijo;
            if (c.rango_aumentado) {
                rank[c.raiz_padre]--;
            }
            cantidad--;
        }
    }
};


// Generadores
std::vector<Edge> makeCompleteGraph(int n);
// Con la misma semilla se obtiene el mismo grafo; por defecto la semilla es aleatoria.
std::vector<Edge> genErdosRenyi(int num_nodes, double proba, unsigned semilla = std::random_device{}());

// Algoritmos base
void bucketKruskalRestricted(int num_nodes, const std::vector<Edge>&G, std::vector<int>& mst, DSU& dsu,
std::vector<int>& wminus2, std::vector<int>& wminus1, std::vector<int>& w0);
bool hasRestrictedSpanningTree(int n, const std::vector<Edge>& G,  DSU& dsu, const int& w0, std::vector<int>& wminus2size);

// Utilidades de Bitstring
int getIndicatorVector(int total_edges, const std::vector<int>& subset, std::vector<char>& indicator);
bool isSpanningTree(int num_nodes, const std::vector<Edge>& fullEdgeList, const std::vector<char>& indicator, DSU& dsu);

// GreyCode Check
bool GreyCodeCheck(const std::vector<char>& mst1, const std::vector<char>& mst2);

// Entrada / salida
std::string bitsATexto(const std::vector<char>& bits);
std::vector<char> textoABits(const std::string& linea);
bool escribirGrafo(const std::string& ruta, int n, const std::vector<Edge>& G);
bool leerGrafo(const std::string& ruta, int& n, std::vector<Edge>& G);
// Lee "completo N" | "er N p" | "archivo ruta" desde argv[i].
// Devuelve cuántos argumentos consumió (0 si hubo error).
int grafoDesdeArgumentos(int argc, char** argv, int i, int& n, std::vector<Edge>& G);
// Crea la carpeta que contiene a 'ruta' si no existe.
void asegurarCarpeta(const std::string& ruta);
