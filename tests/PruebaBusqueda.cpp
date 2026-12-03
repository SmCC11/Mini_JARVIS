#include "FileManager.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <iomanip>

using namespace std;
namespace fs = std::filesystem;

int main() {
    try {
        string carpeta = "build/documentos_prueba";
        fs::create_directories(carpeta);

        // Generar 100 archivos de prueba
        for (int i = 0; i < 100; i++) {
            ofstream archivo(
                carpeta + "/archivo_" + to_string(i) + ".txt"
            );

            for (int j = 0; j < 3000; j++) {
                if (j % 1000 == 0) {
                    archivo << "Redes neuronales y calculo.\n";
                } else {
                    archivo << "Documento de prueba de Jarvis.\n";
                }
            }

            archivo.close();

            if (!archivo) {
                throw runtime_error("Error al generar archivos");
            }
        }

        FileManager gestor(carpeta);

        double tiempoSec = 0.0;
        double tiempoCon = 0.0;

        for (int i = 0; i < 5; i++) {
            auto inicio = chrono::steady_clock::now();

            auto secuencial = gestor.buscarSecuencial("calculo");

            auto medio = chrono::steady_clock::now();

            auto concurrente =
                gestor.buscarConcurrente("calculo", 4);

            auto fin = chrono::steady_clock::now();

            tiempoSec += chrono::duration<double, milli>(
                medio - inicio
            ).count();

            tiempoCon += chrono::duration<double, milli>(
                fin - medio
            ).count();

            if (secuencial.size() != 300 ||
                concurrente.size() != secuencial.size()) {
                throw runtime_error("Resultados incorrectos");
            }

            for (size_t j = 0; j < secuencial.size(); j++) {
                if (secuencial[j].archivo != concurrente[j].archivo ||
                    secuencial[j].linea != concurrente[j].linea ||
                    secuencial[j].contenido != concurrente[j].contenido) {
                    throw runtime_error("Resultados diferentes");
                }
            }
        }

        tiempoSec /= 5;
        tiempoCon /= 5;

        cout << fixed << setprecision(3);

        cout << "Archivos analizados: 100\n";
        cout << "Coincidencias: 300\n";
        cout << "Busqueda secuencial: " << tiempoSec << " ms\n";
        cout << "Busqueda concurrente: " << tiempoCon << " ms\n";
        cout << "Speedup: " << tiempoSec / tiempoCon << "x\n";

        return 0;

    } catch (const exception& error) {
        cerr << "Error: " << error.what() << endl;
        return 1;
    }
}