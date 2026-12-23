// Dibuja una lista de árboles (un bitstring por línea) como imagen PPM.
// Cada fila es un árbol y cada columna una arista: negro = está, blanco = no está.
//
// Uso: visual [arboles.txt] [salida.ppm] [max_filas]
//      (por defecto Resultados/arboles.txt, Resultados/arboles.ppm, 50000)
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

int main(int argc, char** argv) {
    std::string archivoEntrada = argc > 1 ? argv[1] : "Resultados/arboles.txt";
    std::string archivoSalida  = argc > 2 ? argv[2] : "Resultados/arboles.ppm";
    const size_t MAX_ARBOLES   = argc > 3 ? std::stoul(argv[3]) : 50000;
    const int pixelSize = 4;              // tamaño de cada bit en píxeles
    const int marginSize = 1;             // margen gris alrededor
    const unsigned char marginColor = 200;

    std::ifstream input(archivoEntrada);
    if (!input.is_open()) { std::cerr << "No se pudo abrir " << archivoEntrada << "\n"; return 1; }

    std::vector<std::string> lineas;
    std::string linea;
    while (std::getline(input, linea) && lineas.size() < MAX_ARBOLES) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!linea.empty()) lineas.push_back(linea);
    }
    if (lineas.empty()) { std::cerr << "El archivo esta vacio.\n"; return 1; }

    size_t ancho = lineas[0].size() * pixelSize + 2 * marginSize;
    size_t alto  = lineas.size() * pixelSize + 2 * marginSize;

    std::filesystem::path carpeta = std::filesystem::path(archivoSalida).parent_path();
    if (!carpeta.empty()) std::filesystem::create_directories(carpeta);
    std::ofstream ppm(archivoSalida, std::ios::binary);
    ppm << "P6\n" << ancho << " " << alto << "\n255\n";

    auto gris = [&](size_t cuantos) {
        for (size_t i = 0; i < cuantos; ++i) ppm.put(marginColor).put(marginColor).put(marginColor);
    };

    gris(ancho * marginSize);                       // margen superior
    for (const auto& fila : lineas) {
        for (int dy = 0; dy < pixelSize; ++dy) {
            gris(marginSize);                       // margen izquierdo
            for (char bit : fila) {
                unsigned char c = (bit == '1') ? 0 : 255;
                for (int dx = 0; dx < pixelSize; ++dx) ppm.put(c).put(c).put(c);
            }
            gris(marginSize);                       // margen derecho
        }
    }
    gris(ancho * marginSize);                       // margen inferior

    std::cout << "Imagen generada: " << archivoSalida << " (" << lineas.size() << " arboles)\n";
    if (lineas.size() == MAX_ARBOLES)
        std::cout << "Se alcanzo el limite de " << MAX_ARBOLES << " filas; el resto se ignoro.\n";
    return 0;
}
