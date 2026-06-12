#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include "include/graph.hpp" // Asegúrate de que esto incluye tu struct Edge y makeCompleteGraph

using namespace std;

int main() {
    // 1. RECREAR EL GRAFO ORIGINAL
    // Debes asegurarte de que num_nodes sea el mismo con el que generaste la lista
    int num_nodes = 6; 
    vector<Edge> Grafo = makeCompleteGraph(num_nodes);

    // 2. LEER LA LISTA DE SECUENCIAS
    string archivoEntrada = "resultados/bitsetk5.txt";
    ifstream input(archivoEntrada);
    
    if (!input.is_open()) {
        cerr << "❌ Error: No se pudo abrir " << archivoEntrada << "\n";
        return 1;
    }

    vector<string> secuencias;
    string linea;
    while (getline(input, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!linea.empty()) secuencias.push_back(linea);
    }
    input.close();

    if (secuencias.size() < 2) {
        cerr << "⚠️ Se necesitan al menos 2 secuencias para validar una transición.\n";
        return 1;
    }

    // 3. EMPAQUETAR A BITS PARA MAXIMIZAR VELOCIDAD
    vector<uint64_t> arboles_empaquetados(secuencias.size(), 0);
    for (size_t i = 0; i < secuencias.size(); ++i) {
        for (size_t j = 0; j < secuencias[i].size(); ++j) {
            if (secuencias[i][j] == '1') {
                arboles_empaquetados[i] |= (1ULL << j);
            }
        }
    }

    // 4. CICLO DE VALIDACIÓN PIVOTE (XOR)
    bool exito_total = true;
    cout << "\n--- INICIANDO VALIDACIÓN DE PIVOT GRAY CODES ---\n";

    for (size_t i = 0; i < arboles_empaquetados.size() - 1; ++i) {
        uint64_t actual = arboles_empaquetados[i];
        uint64_t siguiente = arboles_empaquetados[i+1];

        // A. Aplicar XOR: Los bits distintos quedan como '1'
        uint64_t diferencias = actual ^ siguiente;

        // B. Verificar que sea exactamente un "bit swap" (distancia de Hamming = 2)
        if (__builtin_popcountll(diferencias) != 2) {
            cout << "❌ Falla en línea " << i+1 << " a " << i+2 
                 << ": No es un bit swap puro. Cambiaron " 
                 << __builtin_popcountll(diferencias) << " aristas.\n";
            exito_total = false;
            break; // Detenemos la validación si se rompe la regla base
        }

        // C. Identificar CÚALES son los dos índices (aristas) que cambiaron
        int pos1 = __builtin_ctzll(diferencias);      // Encuentra el primer 1
        diferencias &= ~(1ULL << pos1);               // Apaga ese 1
        int pos2 = __builtin_ctzll(diferencias);      // Encuentra el segundo 1

        // D. Consultar al Grafo original
        const Edge& arista_A = Grafo[pos1];
        const Edge& arista_B = Grafo[pos2];

        // E. Comprobar si comparten un vértice (u, v)
        bool comparten_vertice = (arista_A.u == arista_B.u) || 
                                 (arista_A.u == arista_B.v) ||
                                 (arista_A.v == arista_B.u) || 
                                 (arista_A.v == arista_B.v);

        if (!comparten_vertice) {
            cout << "❌ Falla estructural en transición " << i+1 << " a " << i+2 << ":\n";
            cout << "   Las aristas permutadas no comparten vértice.\n";
            cout << "   - Arista 1 (Índice " << pos1 << "): Nodos [" << arista_A.u << " - " << arista_A.v << "]\n";
            cout << "   - Arista 2 (Índice " << pos2 << "): Nodos [" << arista_B.u << " - " << arista_B.v << "]\n";
            exito_total = false;
            break; // Detenemos la validación porque la secuencia se rompió
        }
    }

    // 5. RESULTADO FINAL
    if (exito_total) {
        cout << "✅ ÉXITO ABSOLUTO: Las " << secuencias.size() 
             << " secuencias de la lista forman un Pivot Gray Code válido.\n";
        cout << "Cada transición corresponde a un intercambio de aristas adyacentes en el grafo.\n\n";
    }

    return 0;
}