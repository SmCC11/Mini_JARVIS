#pragma once
#include <ostream>
#include <stdexcept>
#include <limits>
#include <utility>

template <typename T>
class Matrix {
private:
    int filas;
    int columnas;
    T* datos;

public:
    Matrix(int f, int c)
        : filas(f), columnas(c), datos(nullptr) {
        if (f <= 0 || c <= 0) {
            throw std::invalid_argument("Dimensiones invalidas");
        }

        if (f > std::numeric_limits<int>::max() / c) {
            throw std::invalid_argument("Matriz demasiado grande");
        }
        datos = new T[filas * columnas]{};
    }

    ~Matrix() {
        delete[] datos;
    }

    Matrix(const Matrix& otra)
    : Matrix(otra.filas, otra.columnas) {

    for (int i = 0; i < filas * columnas; i++) {
        datos[i] = otra.datos[i];
        }
    }

    Matrix& operator=(const Matrix& otra) {
    if (this != &otra) {
        Matrix copia(otra);

        std::swap(filas, copia.filas);
        std::swap(columnas, copia.columnas);
        std::swap(datos, copia.datos);
        }

    return *this;
    }

    T& operator[](int indice) {
        if (indice < 0 || indice >= filas * columnas) {
            throw std::out_of_range("Indice invalido");
        }

        return datos[indice];
    }
    Matrix operator+(const Matrix& otra) const {
    if (filas != otra.filas ||
        columnas != otra.columnas) {

        throw std::invalid_argument(
            "Dimensiones incompatibles"
        );
    }

        Matrix resultado(filas, columnas);

        for (int i = 0; i < filas * columnas; i++) {
        resultado[i] = datos[i] + otra.datos[i];
            }

        return resultado;
    }

    Matrix operator*(const Matrix& otra) const {
    if (columnas != otra.filas) {
        throw std::invalid_argument(
            "No se pueden multiplicar"
        );
    }

        Matrix resultado(filas, otra.columnas);

        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < otra.columnas; j++) {
                for (int k = 0; k < columnas; k++) {

                    resultado[i * otra.columnas + j] +=
                        datos[i * columnas + k] *
                        otra.datos[k * otra.columnas + j];
                }
            }
        }
    return resultado;
    }
    
    friend std::ostream& operator<<(
    std::ostream& salida,
    const Matrix& matriz
    ) {
    for (int i = 0; i < matriz.filas; i++) {
        for (int j = 0; j < matriz.columnas; j++) {
            salida << matriz.datos[
                i * matriz.columnas + j
                ] << " ";
            }

            salida << '\n';
        }
    return salida;
    }

    int getFilas() const {
    return filas;
}

    int getColumnas() const {
    return columnas;
    }

    const T& operator[](int indice) const {
    if (indice < 0 || indice >= filas * columnas) {
        throw std::out_of_range("Indice invalido");
        }
    return datos[indice];
    }
};