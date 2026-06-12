#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main() {
    std::string archivoEntrada = "Resultados/bitset.txt";
    std::string archivoSalida = "Resultados/visualizacion.ppm";
    
    // FRENO DE EMERGENCIA: Máximo de líneas a renderizar
    const size_t MAX_ARBOLES = 50000; 
    const int pixelSize = 4; // Tamaño de cada "bit" en píxeles
    const int marginSize = 1; // 1 píxel de margen a cada lado
    const unsigned char marginColor = 200;

    std::ifstream input(archivoEntrada);
    if (!input.is_open()) {
        std::cerr << "❌ Error: No se pudo abrir " << archivoEntrada << "\n";
        return 1;
    }

    std::vector<std::string> lineas;
    std::string linea;

    // Leer el archivo deteniéndose en EOF o en el límite de seguridad
    while (std::getline(input, linea) && lineas.size() < MAX_ARBOLES) {
        // Limpiar el salto de línea (útil si hay retornos de carro en Windows \r)
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (!linea.empty()) lineas.push_back(linea);
    }
    input.close();

    if (lineas.empty()) {
        std::cerr << "❌ El archivo está vacío.\n";
        return 1;
    }

    // Calcular dimensiones finales
    size_t ancho = lineas[0].size() * pixelSize + (2*marginSize);
    size_t alto = lineas.size() * pixelSize + (2*marginSize);

    std::ofstream ppm(archivoSalida, std::ios::binary);
    ppm << "P6\n" << ancho << " " << alto << "\n255\n";

    // A. Dibujar Margen Superior
    for (int i = 0; i < marginSize; ++i) {
        for (size_t j = 0; j < ancho; ++j) {
            ppm.put(marginColor).put(marginColor).put(marginColor);
        }
    }

// B. Dibujar Datos + Márgenes Laterales
    for (const auto& filaBits : lineas) {
        // Multiplicar la fila verticalmente según pixelSize
        for (int dy = 0; dy < pixelSize; ++dy) {
            
            // 1. Margen Izquierdo
            for (int i = 0; i < marginSize; ++i) {
                ppm.put(marginColor).put(marginColor).put(marginColor);
            }

            // 2. Datos del árbol
            for (char bit : filaBits) {
                // '1' es negro (0), '0' es blanco (255)
                unsigned char colorData = (bit == '1') ? 0 : 255;
                // Multiplicar el bit horizontalmente según pixelSize
                for (int dx = 0; dx < pixelSize; ++dx) {
                    ppm.put(colorData).put(colorData).put(colorData);
                }
            }

            // 3. Margen Derecho
            for (int i = 0; i < marginSize; ++i) {
                ppm.put(marginColor).put(marginColor).put(marginColor);
            }
        }
    }

    // C. Dibujar Margen Inferior
    for (int i = 0; i < marginSize; ++i) {
        for (size_t j = 0; j < ancho; ++j) {
            ppm.put(marginColor).put(marginColor).put(marginColor);
        }
    }
    
    ppm.close();
    std::cout << "Imagen generada: " << archivoSalida << "\n";
    std::cout << "Se renderizaron " << lineas.size() << " arboles.\n";
    
    if (lineas.size() == MAX_ARBOLES) {
        std::cout << "⚠️ Se alcanzó el límite de seguridad. Se ignoró el resto del archivo.\n";
    }

    return 0;
}