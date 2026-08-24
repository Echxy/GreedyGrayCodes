#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>

// Función que verifica si todos los strings del archivo son únicos
bool verificarElementosUnicos(const std::string& nombreArchivo) {
    std::ifstream archivo(nombreArchivo);
    
    // Verificamos que el archivo se haya abierto correctamente
    if (!archivo.is_open()) {
        std::cerr << "Error: No se pudo abrir el archivo '" << nombreArchivo << "'\n";
        // Dependiendo de la lógica de tu programa, podrías lanzar una excepción aquí.
        return false; 
    }

    std::unordered_set<std::string> elementosVistos;
    std::string lineaActual;
    size_t largoEsperado = 0;
    bool primeraLinea = true;

    // Leemos el archivo palabra por palabra (o línea por línea si no hay espacios)
    while (archivo >> lineaActual) {
        
        // (Opcional) Validar que todos tengan el mismo largo, como mencionaste
        if (primeraLinea) {
            largoEsperado = lineaActual.length();
            primeraLinea = false;
        } else if (lineaActual.length() != largoEsperado) {
            std::cerr << "Advertencia: Se encontró un elemento de distinto largo (" 
                      << lineaActual << ")\n";
        }

        // Si el elemento ya está en el set, significa que no son únicos
        if (elementosVistos.find(lineaActual) != elementosVistos.end()) {
            return false; // Se encontró un duplicado
        }

        // Si no está, lo insertamos en el set para recordarlo
        elementosVistos.insert(lineaActual);
    }

    // Si terminamos de leer todo el archivo sin encontrar duplicados, son únicos
    return true;
}

int main() {
    std::string nombreArchivo = "Resultados/bitsetk6.txt"; // Cambia esto por el nombre de tu archivo

    // Ejecutamos la función y mostramos el resultado
    if (verificarElementosUnicos(nombreArchivo)) {
        std::cout << "Todos los elementos en el archivo son ÚNICOS.\n";
    } else {
        std::cout << "Se encontraron elementos DUPLICADOS en el archivo.\n";
    }

    return 0;
}