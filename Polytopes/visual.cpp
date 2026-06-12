#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint> // Necesario para uint64_t

struct Pixel {
    unsigned char r, g, b;
    Pixel(unsigned char red, unsigned char green, unsigned char blue) : r(red), g(green), b(blue) {}
};

class BinToImage {
private:
    const Pixel COLOR_NEGRO = Pixel(0, 0, 0);       
    const Pixel COLOR_OTRO = Pixel(255, 255, 255); 
    
public:
    // El archivo binario no tiene "saltos de línea", por lo que el programa
    // ya no puede adivinar qué tan ancho es el grafo leyendo el string.
    bool generarPPM(const std::string& archivoBin, const std::string& archivoSalida, 
                    size_t numAristas, int pixelSize = 10, int margen = 1) {
        
        std::cout << "\n=== PROCESANDO ARCHIVO BINARIO ===" << std::endl;
        
        // --- PASADA 1: CALCULAR DIMENSIONES EN O(1) ---
        // Abrimos el archivo al final (ate) para sacar el tamaño inmediatamente
        std::ifstream inputBin(archivoBin, std::ios::binary | std::ios::ate);
        if (!inputBin.is_open()) {
            std::cerr << "ERROR: No se pudo abrir '" << archivoBin << "'" << std::endl;
            return false;
        }

        // Calculamos la cantidad de filas dividiendo el peso del archivo por 8 bytes
        std::streamsize fileSize = inputBin.tellg();
        if (fileSize % sizeof(uint64_t) != 0) {
            std::cerr << "ADVERTENCIA: El tamaño del archivo no es múltiplo exacto de 64 bits." << std::endl;
        }
        
        size_t totalFilas = fileSize / sizeof(uint64_t);
        inputBin.seekg(0, std::ios::beg); // Volvemos al inicio para la lectura real

        if (totalFilas == 0) {
            std::cerr << "❌ ERROR: El archivo binario está vacío." << std::endl;
            return false;
        }

        // Calculamos dimensiones
        size_t ancho = (numAristas * pixelSize) + (2 * margen);
        size_t alto = (totalFilas * pixelSize) + (2 * margen);

        std::cout << "📊 Dimensiones calculadas al instante:" << std::endl;
        std::cout << "  - Total de árboles recubridores (filas): " << totalFilas << std::endl;
        std::cout << "  - Aristas activas/inactivas (ancho): " << numAristas << std::endl;
        std::cout << "  - Resolución de la imagen: " << ancho << " x " << alto << " píxeles" << std::endl;

        // --- PASADA 2: LECTURA Y ESCRITURA BINARIA (STREAMING POR BLOQUES) ---
        std::ofstream ppm(archivoSalida, std::ios::binary);
        if (!ppm.is_open()) {
            std::cerr << "❌ ERROR: No se pudo crear el archivo de salida." << std::endl;
            return false;
        }

        // Cabecera P6
        ppm << "P6\n" << ancho << " " << alto << "\n255\n";

        std::vector<unsigned char> filaBuffer(ancho * 3, 255);

        // Imprimir margen superior
        for (int m = 0; m < margen; ++m) {
            ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
        }

        // OPTIMIZACIÓN: Buffer de lectura para el .bin
        // Leemos 100,000 uint64_t por bloque (aprox 800 KB en RAM) para evitar el cuello de botella I/O
        const size_t CHUNK_SIZE = 100000;
        std::vector<uint64_t> readBuffer(CHUNK_SIZE);
        size_t filasRestantes = totalFilas;

        while (filasRestantes > 0) {
            size_t filasALeer = std::min(CHUNK_SIZE, filasRestantes);
            
            // Leemos el bloque completo directo a memoria
            inputBin.read(reinterpret_cast<char*>(readBuffer.data()), filasALeer * sizeof(uint64_t));

            for (size_t i = 0; i < filasALeer; ++i) {
                uint64_t arbol = readBuffer[i];
                
                // Limpiamos la fila a color fondo
                std::fill(filaBuffer.begin(), filaBuffer.end(), 255);

                // Desempaquetamos los bits
                for (size_t j = 0; j < numAristas; ++j) {
                    
                    // Operador bit a bit (AND): Verificamos si el bit en la posición 'j' es 1
                    bool bitActivo = (arbol & (1ULL << j)) != 0;
                    
                    Pixel color = bitActivo ? COLOR_NEGRO : COLOR_OTRO;
                    size_t startX = margen + (j * pixelSize);

                    // Expandir horizontalmente en el buffer
                    for (int dx = 0; dx < pixelSize; ++dx) {
                        size_t idx = (startX + dx) * 3;
                        filaBuffer[idx]     = color.r;
                        filaBuffer[idx + 1] = color.g;
                        filaBuffer[idx + 2] = color.b;
                    }
                }

                // Repetir verticalmente según pixelSize y vaciar al archivo de imagen
                for (int dy = 0; dy < pixelSize; ++dy) {
                    ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
                }
            }
            filasRestantes -= filasALeer;
        }
        
        inputBin.close();

        // Margen inferior
        std::fill(filaBuffer.begin(), filaBuffer.end(), 255);
        for (int m = 0; m < margen; ++m) {
            ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
        }

        ppm.close();
        std::cout << "✅ ¡ÉXITO! Imagen PPM generada.\n";
        return true;
    }
};

int main() {
    BinToImage convertidor;
    std::string archivoBin = "bitset.bin";  
    std::string archivoImagen = "bitset_visual.ppm";
    
    // IMPORTANTE: Debes ingresar manualmente el total de aristas del grafo original.
    // Si estás iterando sobre un grafo completo (K7), esto sería (7*6)/2 = 21 aristas.
    size_t totalAristasGrafo = 6; 
    
    // Generamos con tamaño de pixel 4 y margen 10
    bool exito = convertidor.generarPPM(archivoBin, archivoImagen, totalAristasGrafo, 4, 10);
    
    if (exito) {
        std::cout << "\n🎉 Visualización rápida completada!" << std::endl;
        std::cout << "Transforma a PNG usando:\n👉  pnmtopng " << archivoImagen << " > resultado.png" << std::endl;
    }
    
    return 0;
}