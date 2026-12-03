#pragma once

#include <map>
#include <string>

class MemorySystem {
private:
    std::map<std::string, std::string> datos;
    std::string ruta;

    void cargarArchivo();

    void guardarArchivo(
        const std::map<std::string, std::string>& nuevos
    ) const;

public:
    explicit MemorySystem(
        const std::string& archivo = "data/memoria.bin"
    );

    void guardar(const std::string& clave,
                 const std::string& valor);

    bool consultar(const std::string& clave,
                   std::string& valor) const;
}; 