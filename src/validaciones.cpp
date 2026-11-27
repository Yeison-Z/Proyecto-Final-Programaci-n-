#include "validaciones.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

int leerEntero(const string& mensaje) {
    string linea;
    int valor;

    while (true) {
        cout << mensaje;
        getline(cin, linea);
        stringstream entrada(linea);
        char resto;

        if (entrada >> valor && !(entrada >> resto)) {
            return valor;
        }
        cout << "Entrada invalida. Escriba un numero entero.\n";
    }
}

double leerDouble(const string& mensaje) {
    string linea;
    double valor;

    while (true) {
        cout << mensaje;
        getline(cin, linea);
        stringstream entrada(linea);
        char resto;

        if (entrada >> valor && !(entrada >> resto)) {
            return valor;
        }
        cout << "Entrada invalida. Escriba un numero.\n";
    }
}

string leerTexto(const string& mensaje) {
    string texto;
    do {
        cout << mensaje;
        getline(cin, texto);
        if (texto.empty()) {
            cout << "El texto no puede quedar vacio.\n";
        }
    } while (texto.empty());
    return texto;
}

bool validarCantidad(int cantidad) {
    return cantidad >= 0;
}

bool validarPrecio(double precio) {
    return precio >= 0;
}

bool validarTexto(const string& texto) {
    return !texto.empty();
}

bool confirmarOperacion(const string& mensaje) {
    string respuesta;
    cout << mensaje << " (s/n): ";
    getline(cin, respuesta);
    return respuesta == "s" || respuesta == "S" ||
           respuesta == "si" || respuesta == "SI" ||
           respuesta == "Si";
}
