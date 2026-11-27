#include "inventario.h"
#include "productos.h"
#include "modelos.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>

using namespace std;

void registrarMovimientoInventario(int idProducto, int cantidad,
                                   const string& tipo, const string& motivo) {
    Movimiento m;
    m.idProducto = idProducto;
    m.cantidad = cantidad;
    m.tipo = tipo;
    m.motivo = motivo;
    movimientos.push_back(m);
}

static void consultarExistencias() {
    if (productos.empty()) { cout << "No hay productos en el inventario.\n"; return; }
    cout << "\nID       PRODUCTO                       EXISTENCIAS\n";
    for (size_t i = 0; i < productos.size(); i++) {
        cout << left << setw(9) << productos[i].id
             << setw(32) << productos[i].nombre
             << productos[i].cantidad << "\n";
    }
}

static void registrarEntrada() {
    int id = leerEntero("ID del producto: ");
    int indice = indiceProductoPorId(id);
    if (indice == -1) { cout << "Producto no encontrado.\n"; return; }
    int cantidad = leerEntero("Cantidad que entra: ");
    if (cantidad <= 0) { cout << "La cantidad debe ser mayor que cero.\n"; return; }
    string motivo = leerTexto("Motivo de la entrada: ");
    productos[indice].cantidad += cantidad;
    registrarMovimientoInventario(id, cantidad, "Entrada", motivo);
    cout << "Entrada registrada. Existencias actuales: " << productos[indice].cantidad << "\n";
}

static void registrarSalida() {
    int id = leerEntero("ID del producto: ");
    int indice = indiceProductoPorId(id);
    if (indice == -1) { cout << "Producto no encontrado.\n"; return; }
    int cantidad = leerEntero("Cantidad que sale: ");
    if (cantidad <= 0 || cantidad > productos[indice].cantidad) {
        cout << "Cantidad incorrecta o superior a las existencias disponibles.\n";
        return;
    }
    string motivo = leerTexto("Motivo de la salida: ");
    productos[indice].cantidad -= cantidad;
    registrarMovimientoInventario(id, cantidad, "Salida", motivo);
    cout << "Salida registrada. Existencias actuales: " << productos[indice].cantidad << "\n";
}

static void mostrarAlertas() {
    if (productos.empty()) { cout << "No hay productos registrados para comprobar alertas.\n"; return; }
    bool hayAlertas = false;
    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].cantidad <= productos[i].minimo) {
            cout << "ALERTA: " << productos[i].nombre << " (ID " << productos[i].id
                 << ") tiene " << productos[i].cantidad << " unidades; minimo: "
                 << productos[i].minimo << ".\n";
            hayAlertas = true;
        }
    }
    if (!hayAlertas) cout << "No hay productos por debajo o en el minimo establecido.\n";
}

static void calcularValorInventario() {
    double total = 0;
    for (size_t i = 0; i < productos.size(); i++)
        total += productos[i].cantidad * productos[i].precioCompra;
    cout << fixed << setprecision(2)
         << "Valor del inventario a precio de adquisicion: " << total << "\n";
}

static void mostrarMayorYMenorStock() {
    if (productos.empty()) { cout << "No hay productos registrados.\n"; return; }
    int mayor = productos[0].cantidad;
    int menor = productos[0].cantidad;
    for (size_t i = 1; i < productos.size(); i++) {
        if (productos[i].cantidad > mayor) mayor = productos[i].cantidad;
        if (productos[i].cantidad < menor) menor = productos[i].cantidad;
    }
    cout << "Mayor existencia (" << mayor << "): ";
    for (size_t i = 0; i < productos.size(); i++)
        if (productos[i].cantidad == mayor) cout << productos[i].nombre << " | ";
    cout << "\nMenor existencia (" << menor << "): ";
    for (size_t i = 0; i < productos.size(); i++)
        if (productos[i].cantidad == menor) cout << productos[i].nombre << " | ";
    cout << "\n";
}

static void mostrarHistorialMovimientos() {
    if (movimientos.empty()) { cout << "Todavia no hay movimientos de inventario.\n"; return; }
    for (size_t i = 0; i < movimientos.size(); i++) {
        cout << i + 1 << ". Producto ID " << movimientos[i].idProducto
             << " | " << movimientos[i].tipo << " | Cantidad: "
             << movimientos[i].cantidad << " | Motivo: "
             << movimientos[i].motivo << "\n";
    }
}

void mostrarMenuInventario() {
    int opcion;
    do {
        cout << "\n===== GESTION DE INVENTARIO =====\n"
             << "1. Consultar existencias\n2. Registrar entrada\n3. Registrar salida\n"
             << "4. Alertas de bajo inventario\n5. Valor del inventario\n"
             << "6. Productos con mayor y menor existencia\n7. Historial de movimientos\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: consultarExistencias(); break;
            case 2: registrarEntrada(); break;
            case 3: registrarSalida(); break;
            case 4: mostrarAlertas(); break;
            case 5: calcularValorInventario(); break;
            case 6: mostrarMayorYMenorStock(); break;
            case 7: mostrarHistorialMovimientos(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
