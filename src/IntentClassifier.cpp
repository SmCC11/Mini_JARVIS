#include "IntentClassifier.h"
#include <algorithm>

using I = Intencion;

IntentClassifier::IntentClassifier()
    : ejemplos{
        {"hola", I::SALUDO},
        {"buenos dias", I::SALUDO},
        {"buenas tardes", I::SALUDO},
        {"que onda", I::SALUDO},
        {"hey jarvis", I::SALUDO},
        {"saludos", I::SALUDO},

        {"busca archivo", I::BUSCAR_ARCHIVO},
        {"busca mis notas", I::BUSCAR_ARCHIVO},
        {"encuentra documento", I::BUSCAR_ARCHIVO},
        {"localiza tarea", I::BUSCAR_ARCHIVO},
        {"busca informacion", I::BUSCAR_ARCHIVO},
        {"encuentra apuntes", I::BUSCAR_ARCHIVO},
        {"buscar archivo", I::BUSCAR_ARCHIVO},
        {"buscar informacion", I::BUSCAR_ARCHIVO},

        {"guarda informacion", I::GUARDAR_MEMORIA},
        {"recuerda esto", I::GUARDAR_MEMORIA},
        {"memoriza dato", I::GUARDAR_MEMORIA},
        {"guarda en memoria", I::GUARDAR_MEMORIA},
        {"anota esto", I::GUARDAR_MEMORIA},
        {"registra dato", I::GUARDAR_MEMORIA},
        {"guardar dato", I::GUARDAR_MEMORIA},
        {"guardar informacion", I::GUARDAR_MEMORIA},

        {"consulta memoria", I::CONSULTAR_MEMORIA},
        {"que recuerdas", I::CONSULTAR_MEMORIA},
        {"muestra memoria", I::CONSULTAR_MEMORIA},
        {"recupera dato", I::CONSULTAR_MEMORIA},
        {"dime que sabes", I::CONSULTAR_MEMORIA},
        {"consulta dato", I::CONSULTAR_MEMORIA},
        {"consultar dato", I::CONSULTAR_MEMORIA},
        {"consultar memoria", I::CONSULTAR_MEMORIA},

        {"salir", I::DESPEDIDA},
        {"adios", I::DESPEDIDA},
        {"hasta luego", I::DESPEDIDA},
        {"nos vemos", I::DESPEDIDA},
        {"termina programa", I::DESPEDIDA},
        {"bye", I::DESPEDIDA}
    },
    vocabulario(crearVocabulario()),
    red(static_cast<int>(vocabulario.size()), 16, 5, 0.05) {
}

std::vector<std::string>
IntentClassifier::crearVocabulario() const {

    std::vector<std::string> palabras;

    for (const Ejemplo& ejemplo : ejemplos) {

        for (const std::string& palabra :
             procesador.tokenizar(ejemplo.texto)) {

            if (std::find(palabras.begin(),
                          palabras.end(),
                          palabra) == palabras.end()) {

                palabras.push_back(palabra);
            }
        }
    }

    return palabras;
}

Matrix<double> IntentClassifier::convertir(
    const std::string& texto
) const {

    std::vector<double> valores =
        procesador.vectorizar(texto, vocabulario);

    Matrix<double> entrada(
        1, static_cast<int>(valores.size())
    );

    for (int i = 0; i < entrada.getColumnas(); i++) {
        entrada[i] = valores[i];
    }

    return entrada;
}

void IntentClassifier::entrenar(int epocas) {
    for (int i = 0; i < epocas; i++) {
        for (const Ejemplo& ejemplo : ejemplos) {

            Matrix<double> entrada =
                convertir(ejemplo.texto);

            red.entrenar(
                entrada,
                static_cast<int>(ejemplo.intencion)
            );
        }
    }
}

Intencion IntentClassifier::clasificar(
    const std::string& texto
) const {

    Matrix<double> entrada = convertir(texto);

    bool hayPalabras = false;

    for (int i = 0; i < entrada.getColumnas(); i++) {
        if (entrada[i] != 0.0) {
            hayPalabras = true;
            break;
        }
    }

    if (!hayPalabras) {
        return I::DESCONOCIDA;
    }

    Matrix<double> resultado = red.forward(entrada);

    int mejor = 0;

    for (int i = 1; i < 5; i++) {
        if (resultado[i] > resultado[mejor]) {
            mejor = i;
        }
    }

    if (resultado[mejor] < 0.55) {
        return I::DESCONOCIDA;
    }

    return static_cast<Intencion>(mejor);
}

bool IntentClassifier::prepararModelo() {
    std::string firma = "Mini_JARVIS_v1\n";

    for (const Ejemplo& ejemplo : ejemplos) {
        firma += ejemplo.texto + "|" +
            std::to_string(
                static_cast<int>(ejemplo.intencion)
            ) + "\n";
    }

    if (red.cargarModelo("data/modelo.bin", firma)) {
        return true;
    }

    entrenar(400);

    red.guardarModelo("data/modelo.bin", firma);

    return false;
}