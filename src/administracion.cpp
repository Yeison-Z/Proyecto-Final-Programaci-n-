#include "administracion.h"
#include "modelos.h"
#include "validaciones.h"
#include <iostream>

using namespace std;

void mostrarMenuAdministracion() {
    int opcion;
    do {
        cout << "\n===== ADMINISTRACION DEL SISTEMA =====\n"
             << "1. Ver estado general de los registros\n"
             << "2. Ver reglas principales del sistema\n"
             << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1) {
            cout << "Productos: " << productos.size() << "\n";
            cout << "Proveedores: " << proveedores.size() << "\n";
            cout << "Clientes: " << clientes.size() << "\n";
            cout << "Compras: " << compras.size() << "\n";
            cout << "Ventas registradas: " << ventas.size() << "\n";
            cout << "Movimientos de inventario: " << movimientos.size() << "\n";
            cout << "Movimientos financieros: " << finanzas.size() << "\n";
        } else if (opcion == 2) {
            cout << "- Los identificadores deben ser positivos y unicos en su modulo.\n";
            cout << "- Los precios e importes no pueden ser negativos.\n";
            cout << "- Las cantidades de entradas y salidas deben ser mayores que cero.\n";
            cout << "- No se permite vender mas unidades de las disponibles.\n";
            cout << "- Una compra requiere dinero suficiente en caja.\n";
            cout << "- Los datos se conservan solamente mientras el programa esta abierto.\n";
        } else if (opcion != 0) {
            cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
