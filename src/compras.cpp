#include "compras.h"
#include "modelos.h"
#include "productos.h"
#include "inventario.h"
#include "finanzas.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>

using namespace std;

static int indiceProveedorPorId(int id) {
    for (size_t i = 0; i < proveedores.size(); i++)
        if (proveedores[i].id == id) return static_cast<int>(i);
    return -1;
}

static int siguienteIdCompra() {
    int mayor = 0;
    for (size_t i = 0; i < compras.size(); i++)
        if (compras[i].id > mayor) mayor = compras[i].id;
    return mayor + 1;
}

static void registrarProveedor() {
    Proveedor p;
    p.id = leerEntero("ID del proveedor: ");
    if (p.id <= 0 || indiceProveedorPorId(p.id) != -1) {
        cout << "El ID debe ser positivo y no estar repetido.\n";
        return;
    }
    p.nombre = leerTexto("Nombre del proveedor: ");
    p.contacto = leerTexto("Telefono, correo u otro contacto: ");
    proveedores.push_back(p);
    cout << "Proveedor registrado correctamente.\n";
}

static void listarProveedores() {
    if (proveedores.empty()) { cout << "No hay proveedores registrados.\n"; return; }
    for (size_t i = 0; i < proveedores.size(); i++) {
        cout << "ID: " << proveedores[i].id << " | " << proveedores[i].nombre
             << " | Contacto: " << proveedores[i].contacto << "\n";
    }
}

static void buscarProveedor() {
    if (proveedores.empty()) { cout << "No hay proveedores para buscar.\n"; return; }
    cout << "1. Buscar por identificador\n2. Buscar por nombre\n";
    int opcion = leerEntero("Opcion: ");
    bool encontrado = false;

    if (opcion == 1) {
        int id = leerEntero("ID del proveedor: ");
        int indice = indiceProveedorPorId(id);
        if (indice != -1) {
            cout << "Proveedor: " << proveedores[indice].nombre
                 << " | Contacto: " << proveedores[indice].contacto << "\n";
            encontrado = true;
        }
    } else if (opcion == 2) {
        string nombre = leerTexto("Nombre o parte del nombre: ");
        for (size_t i = 0; i < proveedores.size(); i++) {
            if (proveedores[i].nombre.find(nombre) != string::npos) {
                cout << "ID: " << proveedores[i].id << " | " << proveedores[i].nombre
                     << " | Contacto: " << proveedores[i].contacto << "\n";
                encontrado = true;
            }
        }
    } else {
        cout << "Opcion incorrecta.\n";
        return;
    }
    if (!encontrado) cout << "Proveedor no encontrado.\n";
}

static void registrarCompra() {
    if (proveedores.empty()) {
        cout << "Primero debe registrar al menos un proveedor.\n";
        return;
    }
    if (productos.empty()) {
        cout << "Primero debe registrar productos en el catalogo.\n";
        return;
    }

    listarProveedores();
    int idProveedor = leerEntero("ID del proveedor de esta compra: ");
    if (indiceProveedorPorId(idProveedor) == -1) {
        cout << "Proveedor no encontrado.\n";
        return;
    }

    Compra compra;
    compra.id = siguienteIdCompra();
    compra.idProveedor = idProveedor;
    compra.total = 0;

    cout << "Introduzca los productos. Escriba ID 0 para terminar.\n";
    while (true) {
        int idProducto = leerEntero("ID del producto (0 para terminar): ");
        if (idProducto == 0) break;
        int indice = indiceProductoPorId(idProducto);
        if (indice == -1) { cout << "Producto no encontrado.\n"; continue; }

        int cantidad = leerEntero("Cantidad comprada: ");
        if (cantidad <= 0) { cout << "La cantidad debe ser mayor que cero.\n"; continue; }

        bool agregado = false;
        for (size_t i = 0; i < compra.productos.size(); i++) {
            if (compra.productos[i].idProducto == idProducto) {
                compra.productos[i].cantidad += cantidad;
                compra.total += cantidad * productos[indice].precioCompra;
                agregado = true;
                break;
            }
        }
        if (!agregado) {
            Detalle d;
            d.idProducto = idProducto;
            d.cantidad = cantidad;
            d.precio = productos[indice].precioCompra;
            d.costoUnitario = productos[indice].precioCompra;
            compra.productos.push_back(d);
            compra.total += cantidad * d.precio;
        }
    }

    if (compra.productos.empty()) {
        cout << "Compra cancelada: no se agregaron productos.\n";
        return;
    }

    cout << fixed << setprecision(2)
         << "Total de la compra: " << compra.total << "\n"
         << "Dinero disponible en caja: " << calcularCaja() << "\n";
    if (compra.total > calcularCaja()) {
        cout << "No hay dinero suficiente en caja. Registre un ingreso o capital inicial en Finanzas.\n";
        return;
    }
    if (!confirmarOperacion("Confirma la compra y la entrada al inventario")) {
        cout << "Compra cancelada.\n";
        return;
    }

    compras.push_back(compra);
    for (size_t i = 0; i < compra.productos.size(); i++) {
        int indice = indiceProductoPorId(compra.productos[i].idProducto);
        if (indice != -1) {
            productos[indice].cantidad += compra.productos[i].cantidad;
            registrarMovimientoInventario(compra.productos[i].idProducto,
                                         compra.productos[i].cantidad,
                                         "Entrada", "Compra #" + to_string(compra.id));
        }
    }
    agregarMovimientoFinanciero("Gasto", "Compra #" + to_string(compra.id),
                                "Compra de mercancia", compra.total);
    cout << "Compra registrada. El inventario y la caja fueron actualizados.\n";
}

static void mostrarHistorialCompras() {
    if (compras.empty()) { cout << "No hay compras registradas.\n"; return; }
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < compras.size(); i++) {
        int indiceProveedor = indiceProveedorPorId(compras[i].idProveedor);
        string nombreProveedor = indiceProveedor == -1 ? "Proveedor no disponible" : proveedores[indiceProveedor].nombre;
        cout << "\nCompra #" << compras[i].id << " | Proveedor: " << nombreProveedor
             << " | Total: " << compras[i].total << "\n";
        for (size_t j = 0; j < compras[i].productos.size(); j++) {
            int indiceProducto = indiceProductoPorId(compras[i].productos[j].idProducto);
            string nombreProducto = indiceProducto == -1 ? "Producto eliminado" : productos[indiceProducto].nombre;
            cout << "  " << nombreProducto << " | Cantidad: "
                 << compras[i].productos[j].cantidad << " | Precio unitario: "
                 << compras[i].productos[j].precio << "\n";
        }
    }
}

void mostrarMenuCompras() {
    int opcion;
    do {
        cout << "\n===== COMPRAS Y PROVEEDORES =====\n"
             << "1. Registrar proveedor\n2. Listar proveedores\n3. Buscar proveedor\n"
             << "4. Registrar compra\n5. Historial de compras\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: registrarProveedor(); break;
            case 2: listarProveedores(); break;
            case 3: buscarProveedor(); break;
            case 4: registrarCompra(); break;
            case 5: mostrarHistorialCompras(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
