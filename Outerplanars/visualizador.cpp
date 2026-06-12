#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

struct Pixel {
    unsigned char r, g, b;
    Pixel(unsigned char red, unsigned char green, unsigned char blue) : r(red), g(green), b(blue) {}
};

class BitsetToImage {
private:
    // Usamos unsigned char (1 byte) en lugar de int (4 bytes) para los colores
    const Pixel COLOR_NEGRO = Pixel(0, 0, 0);       
    const Pixel COLOR_OTRO = Pixel(255, 255, 255); 
    
public:
    bool generarPPM(const std::string& archivoBitsets, const std::string& archivoSalida, 
                    int pixelSize = 10, int margen = 1) {
        
        std::cout << "\n=== PROCESANDO ARCHIVO (MODO ULTRA-OPTIMIZADO) ===" << std::endl;
        
        // --- PASADA 1: CALCULAR DIMENSIONES ---
        // Abrimos el archivo solo para contar filas y la longitud máxima, sin guardar contenido.
        std::ifstream inputDimensiones(archivoBitsets);
        if (!inputDimensiones.is_open()) {
            std::cerr << "❌ ERROR: No se pudo abrir '" << archivoBitsets << "'" << std::endl;
            return false;
        }

        size_t totalFilas = 0; // Usamos size_t para evitar desbordamientos de int
        size_t maxLongitudBits = 0;
        std::string linea;

        while (std::getline(inputDimensiones, linea)) {
            // Limpieza rápida de fin de línea
            while (!linea.empty() && (linea.back() == '\r' || linea.back() == '\n' || linea.back() == ' ')) {
                linea.pop_back();
            }
            if (!linea.empty()) {
                totalFilas++;
                if (linea.length() > maxLongitudBits) {
                    maxLongitudBits = linea.length();
                }
            }
        }
        inputDimensiones.close();

        if (totalFilas == 0 || maxLongitudBits == 0) {
            std::cerr << "❌ ERROR: El archivo está vacío o no contiene bitsets válidos." << std::endl;
            return false;
        }

        // Calcular dimensiones finales usando size_t para soportar imágenes gigantes
        size_t bitsPorFila = maxLongitudBits;
        size_t ancho = (bitsPorFila * pixelSize) + (2 * margen);
        size_t alto = (totalFilas * pixelSize) + (2 * margen);

        std::cout << "📊 Dimensiones calculadas:" << std::endl;
        std::cout << "  - Total de bitsets (filas): " << totalFilas << std::endl;
        std::cout << "  - Bits por fila máxima: " << bitsPorFila << std::endl;
        std::cout << "  - Resolución de la imagen: " << ancho << " x " << alto << " píxeles" << std::endl;

        // --- PASADA 2: ESCRIBIR "AL VUELO" (STREAMING) ---
        // Abrimos el archivo de salida en modo BINARIO ('wb' implícito con std::ios::binary)
        std::ofstream ppm(archivoSalida, std::ios::binary);
        if (!ppm.is_open()) {
            std::cerr << "❌ ERROR: No se pudo crear el archivo de salida." << std::endl;
            return false;
        }

        // Cabecera P6 (PPM Binario): Mucho más compacto que P3 (ASCII)
        ppm << "P6\n" << ancho << " " << alto << "\n255\n";

        // Buffer para escribir una fila de píxeles completa a la vez y no saturar el disco
        std::vector<unsigned char> filaBuffer(ancho * 3, 255); // Inicializado con fondo blanco (255)

        // Escribir el margen superior
        for (int m = 0; m < margen; ++m) {
            ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
        }

        // Reabrir el archivo de bitsets para procesar fila por fila
        std::ifstream inputDatos(archivoBitsets);
        
        while (std::getline(inputDatos, linea)) {
            while (!linea.empty() && (linea.back() == '\r' || linea.back() == '\n' || linea.back() == ' ')) {
                linea.pop_back();
            }
            if (linea.empty()) continue;

            // Construir la representación de una fila de bits escalada a píxeles
            // Primero limpiamos el buffer volviéndolo blanco para los márgenes laterales
            std::fill(filaBuffer.begin(), filaBuffer.end(), 255);

            for (size_t j = 0; j < linea.length(); ++j) {
                Pixel color = (linea[j] == '1') ? COLOR_NEGRO : COLOR_OTRO;
                size_t startX = margen + (j * pixelSize);

                // Expandir horizontalmente el bit en el buffer de la fila
                for (int dx = 0; dx < pixelSize && (startX + dx) < ancho; ++dx) {
                    size_t idx = (startX + dx) * 3;
                    filaBuffer[idx]     = color.r;
                    filaBuffer[idx + 1] = color.g;
                    filaBuffer[idx + 2] = color.b;
                }
            }

            // Repetir verticalmente la misma fila buffer según 'pixelSize'
            for (int dy = 0; dy < pixelSize; ++dy) {
                ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
            }
        }
        inputDatos.close();

        // Escribir el margen inferior
        std::fill(filaBuffer.begin(), filaBuffer.end(), 255);
        for (int m = 0; m < margen; ++m) {
            ppm.write(reinterpret_cast<char*>(filaBuffer.data()), filaBuffer.size());
        }

        ppm.close();
        std::cout << "✅ ¡ÉXITO! Imagen guardada como: " << archivoSalida << std::endl;
        return true;
    }
};

int main() {
    BitsetToImage convertidor;
    std::string archivoBitsets = "bitset.txt";  
    std::string archivoImagen = "bitset_visual.ppm";
    
    // Bajamos el pixelSize a 4 y margen a 10 para balancear si el archivo es masivo
    bool exito = convertidor.generarPPM(archivoBitsets, archivoImagen, 4, 10);
    
    if (exito) {
        std::cout << "\n🎉 Visualización completada!" << std::endl;
        std::cout << "Debido a restricciones de librerías nativas, se exportó en PPM Binario (P6)." << std::endl;
        std::cout << "Para transformarlo a un PNG liviano instantáneamente, ejecuta en tu terminal:" << std::endl;
        std::cout << "👉  pnmtopng " << archivoImagen << " > resultado.png   (O usando 'convert')" << std::endl;
    } else {
        return 1;
    }
    return 0;
}