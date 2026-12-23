// Genera todos los árboles generadores de un grafo como código Gray
// (algoritmo del paper de polytopes).
//
// Uso:
//   main completo N              grafo completo K_N
//   main er N p                  Erdős–Rényi G(N, p)
//   main archivo ruta.txt        grafo leído de archivo (el orden de las aristas es el encoding)
// Opciones:
//   --t0 0101...                 árbol inicial (por defecto, el primero lexicográfico)
//   --max K                      detenerse tras K árboles
//   --guardar                    escribir grafo.txt y arboles.txt (por defecto NO se escribe nada)
//   --salida carpeta             escribirlos en esa carpeta en vez de Resultados (implica --guardar)
//   --branching lineal|binario  búsqueda de beta (por defecto lineal); la lista es la misma
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "graph.hpp"
#include "algoritmo.hpp"
#include "branching_binario.hpp"

int main(int argc, char** argv) {
    int n;
    std::vector<Edge> G;
    int usados = grafoDesdeArgumentos(argc, argv, 1, n, G);
    if (usados == 0) {
        std::cerr << "Uso: main (completo N | er N p | archivo ruta) "
                     "[--t0 bits] [--max K] [--guardar] [--salida carpeta] [--branching lineal|binario]\n";
        return 1;
    }

    std::string carpeta = "Resultados";
    std::string t0texto;
    long long maxArboles = -1;
    bool escribir = false; // la lista puede ser gigante: solo se guarda si se pide
    std::string branching = "lineal";
    for (int i = 1 + usados; i < argc; i++) {
        std::string op = argv[i];
        if (op == "--t0" && i + 1 < argc)          t0texto = argv[++i];
        else if (op == "--max" && i + 1 < argc)    maxArboles = std::stoll(argv[++i]);
        else if (op == "--salida" && i + 1 < argc) { carpeta = argv[++i]; escribir = true; }
        else if (op == "--guardar")                escribir = true;
        else if (op == "--branching" && i + 1 < argc) branching = argv[++i];
        else if (op == "--sin-archivo")            escribir = false; // compatibilidad: ya es lo normal
        else { std::cerr << "Opción desconocida: " << op << "\n"; return 1; }
    }

    if (branching != "lineal" && branching != "binario") {
        std::cerr << "--branching debe ser lineal o binario\n";
        return 1;
    }

    std::cout << "Vertices: " << n << "  Aristas: " << G.size() << "\n";

    // El grafo se guarda junto con la lista, porque el validador necesita los dos
    std::string rutaGrafo = carpeta + "/grafo.txt";
    std::string rutaArboles = carpeta + "/arboles.txt";
    if (escribir && !escribirGrafo(rutaGrafo, n, G)) {
        std::cerr << "No se pudo escribir " << rutaGrafo << "\n";
        return 1;
    }

    std::vector<char> T0;
    if (t0texto.empty()) {
        T0 = arbolInicial(G, n);
        if (T0.empty()) { std::cerr << "El grafo no es conexo: no hay arbol generador.\n"; return 1; }
    } else {
        T0 = textoABits(t0texto);
        DSU dsu(n);
        if (T0.size() != G.size() || !isSpanningTree(n, G, T0, dsu)) {
            std::cerr << "--t0 no es un arbol generador de este grafo.\n";
            return 1;
        }
    }

    std::ofstream archivo;
    if (escribir) {
        archivo.open(rutaArboles);
        if (!archivo.is_open()) { std::cerr << "No se pudo abrir " << rutaArboles << "\n"; return 1; }
    }

    Ramificador ramificar; // vacío = versión lineal
    if (branching == "binario") ramificar = BranchingBinario(G, n);

    auto inicio = std::chrono::steady_clock::now();
    long long total = recorrerArboles(G, n, T0, [&](const std::vector<char>& T) {
        if (escribir) archivo << bitsATexto(T) << '\n';
        return maxArboles < 0 || --maxArboles > 0;
    }, ramificar);
    double segundos = std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();

    std::cout << "Arboles generados: " << total << "\n";
    std::cout << "Branching: " << branching << "\n";
    std::cout << "Tiempo: " << segundos << " s\n";
    if (escribir) std::cout << "Grafo:   " << rutaGrafo << "\nArboles: " << rutaArboles << "\n";
    else          std::cout << "Lista no guardada (usar --guardar para escribirla)\n";
    return 0;
}
