#include <iostream>
#include <vector>
#include "IntentClassifier.h"
using namespace std;

int main() {
    IntentClassifier clasificador;
    clasificador.entrenar(400);

    using I = Intencion;

    vector<Ejemplo> pruebas = {
        {"hola jarvis", I::SALUDO},
        {"buenas noches", I::SALUDO},
        {"hey", I::SALUDO},
        {"buenos dias asistente", I::SALUDO},

        {"busca el documento", I::BUSCAR_ARCHIVO},
        {"encuentra mis notas", I::BUSCAR_ARCHIVO},
        {"localiza archivo", I::BUSCAR_ARCHIVO},
        {"busca tarea", I::BUSCAR_ARCHIVO},

        {"guarda este dato", I::GUARDAR_MEMORIA},
        {"recuerda mi nombre", I::GUARDAR_MEMORIA},
        {"memoriza informacion", I::GUARDAR_MEMORIA},
        {"registra en memoria", I::GUARDAR_MEMORIA},

        {"consulta mi memoria", I::CONSULTAR_MEMORIA},
        {"que sabes de mi", I::CONSULTAR_MEMORIA},
        {"muestra datos", I::CONSULTAR_MEMORIA},
        {"recupera informacion", I::CONSULTAR_MEMORIA},

        {"salir del programa", I::DESPEDIDA},
        {"hasta luego jarvis", I::DESPEDIDA},
        {"termina jarvis", I::DESPEDIDA},
        {"adios asistente", I::DESPEDIDA}
    };

    int aciertos = 0;

    for (const Ejemplo& prueba : pruebas) {
        Intencion resultado =
            clasificador.clasificar(prueba.texto);

        if (resultado == prueba.intencion) {
            aciertos++;
            cout << "[Correcto] ";
        } else {
            cout << "[Error] ";
        }

        cout << prueba.texto << endl;
    }

    double precision = 100.0 * aciertos / pruebas.size();

    cout << "\nAciertos: " << aciertos << endl;
    cout << "Precision: " << precision << "%" << endl;

    return 0;
}