#include "Jarvis.h"
#include "Action.h"
#include "JarvisError.h"
#include <iostream>
using namespace std;

void Jarvis::iniciar() {
    cout << "Iniciando Mini_JARVIS..." << endl;

    if (clasificador.prepararModelo()) {
        cout << "Modelo neuronal cargado." << endl;
    } else {
        cout << "Modelo neuronal entrenado y guardado." << endl;
    }

    GreetingAction saludo;
    ExitAction despedida;
    MemoryAction guardar(memoria, true);
    MemoryAction consultar(memoria, false);
    SearchAction buscar(gestorArchivos);

    cout << "Sistema listo, Samuel." << endl;

    string mensaje;

    while (true) {
        cout << "\nUsuario: ";

        if (!getline(cin, mensaje)) {
            break;
        }

        Intencion intencion =
            clasificador.clasificar(mensaje);

        Action* accion = nullptr;

        switch (intencion) {
            case Intencion::SALUDO:
                accion = &saludo;
                break;

            case Intencion::BUSCAR_ARCHIVO:
                accion = &buscar;
                break;

            case Intencion::GUARDAR_MEMORIA:
                accion = &guardar;
                break;

            case Intencion::CONSULTAR_MEMORIA:
                accion = &consultar;
                break;

            case Intencion::DESPEDIDA:
                accion = &despedida;
                break;

            default:
                cout << "Jarvis: No comprendi tu instruccion." << endl;
                continue;
        }

        try {
            if (!accion->ejecutar()) {
                break;
            }
        } catch (const JarvisError& error) {
            cout << "Jarvis: " << error.what() << endl;
        } catch (const exception& error) {
            cout << "Error: " << error.what() << endl;
        }
    }
}