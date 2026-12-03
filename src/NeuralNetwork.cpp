#include <cmath>
#include <algorithm>
#include <random>
#include "NeuralNetwork.h"
#include "JarvisError.h"
#include <fstream>
#include <filesystem>
#include <cstdint>

NeuralNetwork::NeuralNetwork(
    int e, int o, int s, double lr
)
    : entradas(e),
      ocultas(o),
      salidas(s),
      W1(e, o),
      W2(o, s),
      B1(1, o),
      B2(1, s),
      learningRate(lr) {

    inicializarPesos();
}
void NeuralNetwork::inicializarPesos() {
    std::mt19937 generador(42);

    std::uniform_real_distribution<double>
        distribucion(-0.5, 0.5);

    for (int i = 0; i < entradas * ocultas; i++) {
        W1[i] = distribucion(generador);
    }

    for (int i = 0; i < ocultas * salidas; i++) {
        W2[i] = distribucion(generador);
    }
}

Matrix<double> NeuralNetwork::forward(
    const Matrix<double>& entrada
) const {

    Matrix<double> H = (entrada * W1) + B1;

    // Funcion de activacion ReLU
    for (int i = 0; i < ocultas; i++) {
        H[i] = std::max(0.0, H[i]);
    }

    Matrix<double> Y = (H * W2) + B2;

    // Funcion Softmax
    double mayor = Y[0];

    for (int i = 1; i < salidas; i++) {
        if (Y[i] > mayor) {
            mayor = Y[i];
        }
    }

    double suma = 0.0;

    for (int i = 0; i < salidas; i++) {
        Y[i] = std::exp(Y[i] - mayor);
        suma += Y[i];
    }

    for (int i = 0; i < salidas; i++) {
        Y[i] /= suma;
    }

    return Y;
}

double NeuralNetwork::entrenar(
    const Matrix<double>& entrada,
    int objetivo
) {
    if (objetivo < 0 || objetivo >= salidas) {
        throw std::out_of_range("Objetivo invalido");
    }

    // Propagacion que va hacia adelante
    Matrix<double> H = (entrada * W1) + B1;

    for (int i = 0; i < ocultas; i++) {
        H[i] = std::max(0.0, H[i]);
    }

    Matrix<double> Y = forward(entrada);

    // Funcion de la perdida
    double perdida = -std::log(
        std::max(Y[objetivo], 1e-15)
    );

    // Gradiente de la capa de salida
    Matrix<double> errorSalida = Y;
    errorSalida[objetivo] -= 1.0;

    // Gradiente de la capa oculta
    Matrix<double> errorOculta(1, ocultas);

    for (int j = 0; j < ocultas; j++) {
        for (int k = 0; k < salidas; k++) {
            errorOculta[j] +=
                errorSalida[k] * W2[j * salidas + k];
        }

        if (H[j] <= 0.0) {
            errorOculta[j] = 0.0;
        }
    }

    // Actualizar pesos de salida
    for (int j = 0; j < ocultas; j++) {
        for (int k = 0; k < salidas; k++) {
            W2[j * salidas + k] -=
                learningRate * H[j] * errorSalida[k];
        }
    }

    // Actualizar pesos de entrada
    for (int i = 0; i < entradas; i++) {
        for (int j = 0; j < ocultas; j++) {
            W1[i * ocultas + j] -=
                learningRate * entrada[i] * errorOculta[j];
        }
    }

    // Actualizar sesgos
    for (int j = 0; j < ocultas; j++) {
        B1[j] -= learningRate * errorOculta[j];
    }

    for (int k = 0; k < salidas; k++) {
        B2[k] -= learningRate * errorSalida[k];
    }

    return perdida;
}

static void escribirMatriz(
    std::ofstream& archivo,
    const Matrix<double>& matriz
) {
    int total = matriz.getFilas() * matriz.getColumnas();

    for (int i = 0; i < total; i++) {
        double valor = matriz[i];

        archivo.write(
            reinterpret_cast<const char*>(&valor),
            sizeof(valor)
        );
    }
}

static bool leerMatriz(
    std::ifstream& archivo,
    Matrix<double>& matriz
) {
    int total = matriz.getFilas() * matriz.getColumnas();

    for (int i = 0; i < total; i++) {
        double valor;

        if (!archivo.read(
                reinterpret_cast<char*>(&valor),
                sizeof(valor)) || !std::isfinite(valor)) {
            return false;
        }

        matriz[i] = valor;
    }

    return true;
}

void NeuralNetwork::guardarModelo(
    const std::string& ruta,
    const std::string& firma
) const {

    std::filesystem::create_directories("data");

    std::string temporal = ruta + ".tmp";

    std::ofstream archivo(temporal, std::ios::binary);

    std::uint32_t cabecera[] = {
        1,
        static_cast<std::uint32_t>(entradas),
        static_cast<std::uint32_t>(ocultas),
        static_cast<std::uint32_t>(salidas),
        static_cast<std::uint32_t>(firma.size())
    };

    archivo.write(
        reinterpret_cast<const char*>(cabecera),
        sizeof(cabecera)
    );

    archivo.write(firma.data(), firma.size());

    escribirMatriz(archivo, W1);
    escribirMatriz(archivo, W2);
    escribirMatriz(archivo, B1);
    escribirMatriz(archivo, B2);

    archivo.close();

    if (!archivo) {
        throw NeuralNetworkError("No se pudo guardar el modelo");
    }

    std::error_code error;
    std::filesystem::rename(temporal, ruta, error);

    if (error) {
        throw NeuralNetworkError("No se pudo reemplazar el modelo");
    }
}

bool NeuralNetwork::cargarModelo(
    const std::string& ruta,
    const std::string& firma
) {

    std::ifstream archivo(ruta, std::ios::binary);

    if (!archivo) return false;

    std::uint32_t cabecera[5]{};

    if (!archivo.read(
            reinterpret_cast<char*>(cabecera),
            sizeof(cabecera))) {
        return false;
    }

    if (cabecera[0] != 1 ||
        cabecera[1] != static_cast<std::uint32_t>(entradas) ||
        cabecera[2] != static_cast<std::uint32_t>(ocultas) ||
        cabecera[3] != static_cast<std::uint32_t>(salidas) ||
        cabecera[4] != firma.size()) {
        return false;
    }

    std::string guardada(firma.size(), '\0');

    if (!archivo.read(guardada.data(), guardada.size()) ||
        guardada != firma) {
        return false;
    }

    Matrix<double> pesos1(entradas, ocultas);
    Matrix<double> pesos2(ocultas, salidas);
    Matrix<double> sesgos1(1, ocultas);
    Matrix<double> sesgos2(1, salidas);

    if (!leerMatriz(archivo, pesos1) ||
        !leerMatriz(archivo, pesos2) ||
        !leerMatriz(archivo, sesgos1) ||
        !leerMatriz(archivo, sesgos2)) {
        return false;
    }

    W1 = pesos1;
    W2 = pesos2;
    B1 = sesgos1;
    B2 = sesgos2;

    return true;
}