#pragma once

#include "TextProcessor.h"
#include <filesystem>
#include <string>
#include <vector>

struct ResultadoBusqueda {
    std::string archivo;
    int linea;
    std::string contenido;
};

class FileManager {
private:
    std::string carpeta;
    TextProcessor procesador;

    std::vector<std::filesystem::path>
        listarArchivos() const;

    std::vector<ResultadoBusqueda> buscarEnArchivo(
        const std::filesystem::path& ruta,
        const std::string& termino
    ) const;

public:
    explicit FileManager(
        const std::string& ruta = "data/documentos"
    );

    std::vector<ResultadoBusqueda> buscarSecuencial(
        const std::string& termino
    ) const;

    std::vector<ResultadoBusqueda> buscarConcurrente(
    const std::string& termino,
    int cantidadHilos = 4
    ) const;
}; 