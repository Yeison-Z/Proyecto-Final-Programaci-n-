#include "menu.h"
#include "productos.h"
#include "inventario.h"
#include "compras.h"
#include "ventas.h"
#include "finanzas.h"
#include "reportes.h"
#include "administracion.h"
#include "validaciones.h"
#include <iostream>

using namespace std;

void mostrarMenu() {
    int opcion;
    do {
        cout << "\n========================================\n"
             << "       SISTEMA DE GESTION HEATHCLIFF\n"
             << "========================================\n"
             << "1. Gestion de productos\n"
             << "2. Gestion de inventario\n"
             << "3. Compras y proveedores\n"
             << "4. Ventas y clientes\n"
             << "5. Finanzas y caja\n"
             << "6. Reportes y estadisticas\n"
             << "7. Administracion y validaciones\n"
             << "0. Salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: mostrarMenuProductos(); break;
            case 2: mostrarMenuInventario(); break;
            case 3: mostrarMenuCompras(); break;
            case 4: mostrarMenuVentas(); break;
            case 5: mostrarMenuFinanzas(); break;
            case 6: mostrarMenuReportes(); break;
            case 7: mostrarMenuAdministracion(); break;
            case 0:
                if (!confirmarOperacion("Desea cerrar el programa")) opcion = -1;
                else cout << "Programa finalizado. Los datos en memoria se perderan.\n";
                break;
            default: cout << "Opcion incorrecta. Seleccione una opcion del menu.\n";
        }
    } while (opcion != 0);
}
