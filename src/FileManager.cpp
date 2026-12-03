#include "FileManager.h"
#include "JarvisError.h"
#include <fstream>
#include <algorithm>
#include <thread>
#include <mutex>
#include <exception>

namespace fs = std::filesystem;

FileManager::FileManager(const std::string& ruta)
    : carpeta(ruta) {
}

std::vector<fs::path> FileManager::listarArchivos() const {
    std::vector<fs::path> archivos;

    try {
        if (!fs::is_directory(carpeta)) {
            throw FileError("No existe la carpeta de documentos");
        }

        for (const auto& entrada :
             fs::directory_iterator(carpeta)) {

            if (!entrada.is_symlink() &&
                entrada.is_regular_file() &&
                entrada.path().extension() == ".txt") {

                archivos.push_back(entrada.path());
            }
        }
    } catch (const fs::filesystem_error& error) {
        throw FileError(error.what());
    }

    std::sort(archivos.begin(), archivos.end());

    return archivos;
}

std::vector<ResultadoBusqueda> FileManager::buscarEnArchivo(
    const fs::path& ruta,
    const std::string& termino
) const {

    std::ifstream archivo(ruta);

    if (!archivo) {
        throw FileError("No se pudo abrir: " + ruta.string());
    }

    std::vector<ResultadoBusqueda> resultados;
    std::string linea;
    int numero = 0;

    while (std::getline(archivo, linea)) {
        numero++;

        std::string texto = procesador.normalizar(linea);

        if (texto.find(termino) != std::string::npos) {
            resultados.push_back({
                ruta.string(),
                numero,
                linea
            });
        }
    }

    if (archivo.bad()) {
        throw FileError("Error durante la lectura");
    }

    return resultados;
}

std::vector<ResultadoBusqueda> FileManager::buscarSecuencial(
    const std::string& termino
) const {

    std::vector<ResultadoBusqueda> resultados;

    if (procesador.tokenizar(termino).empty()) {
        throw FileError("Busqueda vacia");
    }

    std::string buscado = procesador.normalizar(termino);

    for (const auto& ruta : listarArchivos()) {
        auto encontrados = buscarEnArchivo(ruta, buscado);

        resultados.insert(resultados.end(),
                          encontrados.begin(),
                          encontrados.end());
    }

    return resultados;
}

std::vector<ResultadoBusqueda> FileManager::buscarConcurrente(
    const std::string& termino,
    int cantidadHilos
) const {

    if (cantidadHilos <= 0 || cantidadHilos > 64) {
        throw FileError("Cantidad de hilos invalida");
    }

    if (procesador.tokenizar(termino).empty()) {
        throw FileError("Busqueda vacia");
    }

    auto archivos = listarArchivos();
    std::string buscado = procesador.normalizar(termino);

    std::vector<ResultadoBusqueda> resultados;
    std::vector<std::thread> hilos;
    std::mutex mutexResultados;
    std::exception_ptr error;

    auto tarea = [&](int id) {
        try {
            std::vector<ResultadoBusqueda> locales;

            for (std::size_t i = id;
                 i < archivos.size();
                 i += cantidadHilos) {

                auto encontrados =
                    buscarEnArchivo(archivos[i], buscado);

                locales.insert(locales.end(),
                               encontrados.begin(),
                               encontrados.end());
            }

            std::lock_guard<std::mutex> bloqueo(mutexResultados);

            resultados.insert(resultados.end(),
                              locales.begin(),
                              locales.end());

        } catch (...) {
            std::lock_guard<std::mutex> bloqueo(mutexResultados);

            if (!error) {
                error = std::current_exception();
            }
        }
    };

    try {
        for (int i = 0; i < cantidadHilos; i++) {
            hilos.emplace_back(tarea, i);
        }
    } catch (...) {
        for (auto& hilo : hilos) {
            hilo.join();
        }

        throw;
    }

    for (auto& hilo : hilos) {
        hilo.join();
    }

    if (error) {
        std::rethrow_exception(error);
    }

    std::sort(resultados.begin(), resultados.end(),
        [](const ResultadoBusqueda& a,
           const ResultadoBusqueda& b) {

            if (a.archivo != b.archivo) {
                return a.archivo < b.archivo;
            }

            return a.linea < b.linea;
        }
    );

    return resultados;
}