#include "MemorySystem.h"
#include "JarvisError.h"
#include <fstream>
#include <filesystem>
#include <cstdint>

namespace fs = std::filesystem;

static void escribirTexto(std::ofstream& archivo,
                          const std::string& texto) {
    std::uint32_t longitud =
        static_cast<std::uint32_t>(texto.size());

    archivo.write(
        reinterpret_cast<const char*>(&longitud),
        sizeof(longitud)
    );

    archivo.write(texto.data(), longitud);
}

static std::string leerTexto(std::ifstream& archivo) {
    std::uint32_t longitud = 0;

    if (!archivo.read(
            reinterpret_cast<char*>(&longitud),
            sizeof(longitud)) || longitud > 65536) {

        throw MemoryError("Longitud invalida");
    }

    std::string texto(longitud, '\0');

    if (!archivo.read(texto.data(), longitud)) {
        throw MemoryError("Archivo de memoria incompleto");
    }

    return texto;
}

MemorySystem::MemorySystem(const std::string& archivo)
    : ruta(archivo) {
    cargarArchivo();
}

void MemorySystem::cargarArchivo() {
    std::error_code error;
    bool existe = fs::exists(ruta, error);

    if (error) {
        throw MemoryError("No se pudo consultar el archivo de memoria");
    }

    if (!existe) {
        return;
    }

    std::ifstream archivo(ruta, std::ios::binary);

    std::uint32_t cantidad = 0;

    if (!archivo.read(
            reinterpret_cast<char*>(&cantidad),
            sizeof(cantidad)) || cantidad > 10000) {

        throw MemoryError("Archivo de memoria invalido");
    }

    for (std::uint32_t i = 0; i < cantidad; i++) {
        std::string clave = leerTexto(archivo);
        std::string valor = leerTexto(archivo);

        if (clave.empty() || valor.empty()) {
            throw MemoryError("Registro de memoria invalido");
        }

        datos[clave] = valor;
    }
}

void MemorySystem::guardarArchivo(
    const std::map<std::string, std::string>& nuevos
) const {

    std::error_code error;
    fs::path carpeta = fs::path(ruta).parent_path();

    if (!carpeta.empty()) {
        fs::create_directories(carpeta, error);

        if (error) {
            throw MemoryError("No se pudo crear la carpeta de memoria");
        }
    }

    std::string temporal = ruta + ".tmp";
    std::ofstream archivo(temporal, std::ios::binary);

    std::uint32_t cantidad =
        static_cast<std::uint32_t>(nuevos.size());

    archivo.write(
        reinterpret_cast<const char*>(&cantidad),
        sizeof(cantidad)
    );

    for (const auto& registro : nuevos) {
        escribirTexto(archivo, registro.first);
        escribirTexto(archivo, registro.second);
    }

    archivo.close();

    if (!archivo) {
        throw MemoryError("No se pudo escribir la memoria");
    }

    fs::rename(temporal, ruta, error);

    if (error) {
        throw MemoryError("No se pudo guardar el archivo de memoria");
    }
}

void MemorySystem::guardar(const std::string& clave,
                           const std::string& valor) {

    if (clave.empty() || valor.empty() ||
        clave.size() > 65536 || valor.size() > 65536) {

        throw MemoryError("Dato de memoria invalido");
    }

    auto nuevos = datos;
    nuevos[clave] = valor;

    if (nuevos.size() > 10000) {
        throw MemoryError("Memoria llena");
    }

    guardarArchivo(nuevos);
    datos.swap(nuevos);
}

bool MemorySystem::consultar(const std::string& clave,
                             std::string& valor) const {

    auto posicion = datos.find(clave);

    if (posicion == datos.end()) {
        return false;
    }

    valor = posicion->second;

    return true;
}