#include "administracion.h"
#include "modelos.h"

#include <iostream>
#include <limits>

using namespace std;

namespace {

int leerOpcionAdministracion() {
    int opcion;

    while (true) {
        cout << "Opcion: ";

        if (cin >> opcion) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return opcion;
        }

        cout << "Entrada no valida. Introduzca un numero entero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void mostrarEstadoRegistros() {
    cout << "\n===== ESTADO GENERAL DEL SISTEMA =====\n";
    cout << "Productos: " << productos.size() << '\n';
    cout << "Proveedores: " << proveedores.size() << '\n';
    cout << "Clientes: " << clientes.size() << '\n';
    cout << "Compras registradas: " << compras.size() << '\n';
    cout << "Ventas registradas: " << ventas.size() << '\n';
    cout << "Movimientos de inventario: " << movimientos.size() << '\n';
    cout << "Movimientos financieros: " << finanzas.size() << '\n';
}

void mostrarReglasSistema() {
    cout << "\n===== REGLAS PRINCIPALES DEL SISTEMA =====\n";
    cout << "1. Los identificadores deben ser positivos y unicos dentro de su modulo.\n";
    cout << "2. Los precios y los importes no pueden ser negativos.\n";
    cout << "3. Las cantidades de entradas y salidas deben ser mayores que cero.\n";
    cout << "4. No se permite vender mas unidades de las disponibles.\n";
    cout << "5. Las operaciones deben actualizar el inventario y la caja de forma coherente.\n";
    cout << "6. Los datos se conservan solamente mientras el programa esta abierto.\n";
}

} // namespace

void mostrarMenuAdministracion() {
    int opcion;

    do {
        cout << "\n===== ADMINISTRACION DEL SISTEMA =====\n"
             << "1. Ver estado general de los registros\n"
             << "2. Ver reglas principales del sistema\n"
             << "0. Volver al menu principal\n";

        opcion = leerOpcionAdministracion();

        switch (opcion) {
            case 1:
                mostrarEstadoRegistros();
                break;
            case 2:
                mostrarReglasSistema();
                break;
            case 0:
                cout << "Regresando al menu principal...\n";
                break;
            default:
                cout << "Opcion incorrecta. Seleccione 0, 1 o 2.\n";
        }
    } while (opcion != 0);
}
