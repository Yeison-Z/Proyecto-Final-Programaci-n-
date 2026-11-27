#include "ventas.h"
#include "modelos.h"
#include "productos.h"
#include "inventario.h"
#include "finanzas.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>

using namespace std;

static int indiceClientePorId(int id) {
    for (size_t i = 0; i < clientes.size(); i++)
        if (clientes[i].id == id) return static_cast<int>(i);
    return -1;
}

static int indiceVentaPorId(int id) {
    for (size_t i = 0; i < ventas.size(); i++)
        if (ventas[i].id == id) return static_cast<int>(i);
    return -1;
}

static int siguienteIdVenta() {
    int mayor = 0;
    for (size_t i = 0; i < ventas.size(); i++)
        if (ventas[i].id > mayor) mayor = ventas[i].id;
    return mayor + 1;
}

static void registrarCliente() {
    Cliente c;
    c.id = leerEntero("ID del cliente: ");
    if (c.id <= 0 || indiceClientePorId(c.id) != -1) {
        cout << "El ID debe ser positivo y no estar repetido.\n";
        return;
    }
    c.nombre = leerTexto("Nombre del cliente: ");
    cout << "Contacto (puede dejarse vacio): ";
    getline(cin, c.contacto);
    clientes.push_back(c);
    cout << "Cliente registrado correctamente.\n";
}

static void listarClientes() {
    if (clientes.empty()) { cout << "No hay clientes registrados.\n"; return; }
    for (size_t i = 0; i < clientes.size(); i++) {
        cout << "ID: " << clientes[i].id << " | " << clientes[i].nombre
             << " | Contacto: " << clientes[i].contacto << "\n";
    }
}

static void buscarCliente() {
    if (clientes.empty()) { cout << "No hay clientes para buscar.\n"; return; }
    int id = leerEntero("ID del cliente: ");
    int indice = indiceClientePorId(id);
    if (indice == -1) cout << "Cliente no encontrado.\n";
    else cout << "Cliente: " << clientes[indice].nombre
              << " | Contacto: " << clientes[indice].contacto << "\n";
}

static void registrarVenta() {
    if (productos.empty()) { cout << "No hay productos registrados.\n"; return; }

    listarClientes();
    int idCliente = leerEntero("ID del cliente (0 si es una venta sin cliente): ");
    if (idCliente != 0 && indiceClientePorId(idCliente) == -1) {
        cout << "Cliente no encontrado.\n";
        return;
    }

    Venta venta;
    venta.id = siguienteIdVenta();
    venta.idCliente = idCliente;
    venta.total = 0;
    venta.anulada = false;

    cout << "Introduzca los productos. Escriba ID 0 para terminar.\n";
    while (true) {
        int idProducto = leerEntero("ID del producto (0 para terminar): ");
        if (idProducto == 0) break;
        int indice = indiceProductoPorId(idProducto);
        if (indice == -1) { cout << "Producto no encontrado.\n"; continue; }

        int cantidad = leerEntero("Cantidad que desea vender: ");
        if (cantidad <= 0) { cout << "La cantidad debe ser mayor que cero.\n"; continue; }

        int cantidadYaAgregada = 0;
        int posicion = -1;
        for (size_t i = 0; i < venta.productos.size(); i++) {
            if (venta.productos[i].idProducto == idProducto) {
                cantidadYaAgregada = venta.productos[i].cantidad;
                posicion = static_cast<int>(i);
                break;
            }
        }
        if (cantidad + cantidadYaAgregada > productos[indice].cantidad) {
            cout << "No hay existencias suficientes. Disponibles: "
                 << productos[indice].cantidad - cantidadYaAgregada << "\n";
            continue;
        }

        if (posicion == -1) {
            Detalle d;
            d.idProducto = idProducto;
            d.cantidad = cantidad;
            d.precio = productos[indice].precioVenta;
            d.costoUnitario = productos[indice].precioCompra;
            venta.productos.push_back(d);
        } else {
            venta.productos[posicion].cantidad += cantidad;
        }
        venta.total += cantidad * productos[indice].precioVenta;
    }

    if (venta.productos.empty()) {
        cout << "Venta cancelada: no se agregaron productos.\n";
        return;
    }

    cout << fixed << setprecision(2) << "\nResumen de venta #" << venta.id << "\n";
    for (size_t i = 0; i < venta.productos.size(); i++) {
        int indice = indiceProductoPorId(venta.productos[i].idProducto);
        cout << productos[indice].nombre << " | Unidades: " << venta.productos[i].cantidad
             << " | Subtotal: " << venta.productos[i].cantidad * venta.productos[i].precio << "\n";
    }
    cout << "TOTAL: " << venta.total << "\n";

    if (!confirmarOperacion("Confirma la venta")) {
        cout << "Venta cancelada. No se modifico el inventario.\n";
        return;
    }

    ventas.push_back(venta);
    for (size_t i = 0; i < venta.productos.size(); i++) {
        int indice = indiceProductoPorId(venta.productos[i].idProducto);
        if (indice != -1) {
            productos[indice].cantidad -= venta.productos[i].cantidad;
            registrarMovimientoInventario(venta.productos[i].idProducto,
                                         venta.productos[i].cantidad,
                                         "Salida", "Venta #" + to_string(venta.id));
        }
    }
    agregarMovimientoFinanciero("Ingreso", "Venta #" + to_string(venta.id),
                                "Venta", venta.total);
    cout << "Venta registrada. Inventario y caja actualizados.\n";
}

static void mostrarHistorialVentas() {
    if (ventas.empty()) { cout << "No hay ventas registradas.\n"; return; }
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < ventas.size(); i++) {
        cout << "\nVenta #" << ventas[i].id << " | Total: " << ventas[i].total
             << " | Estado: " << (ventas[i].anulada ? "ANULADA" : "ACTIVA") << "\n";
        if (ventas[i].idCliente == 0) cout << "Cliente: No registrado\n";
        else {
            int ic = indiceClientePorId(ventas[i].idCliente);
            cout << "Cliente: " << (ic == -1 ? "No disponible" : clientes[ic].nombre) << "\n";
        }
        for (size_t j = 0; j < ventas[i].productos.size(); j++) {
            int ip = indiceProductoPorId(ventas[i].productos[j].idProducto);
            string nombre = ip == -1 ? "Producto eliminado" : productos[ip].nombre;
            cout << "  " << nombre << " | Unidades: " << ventas[i].productos[j].cantidad
                 << " | Precio unitario: " << ventas[i].productos[j].precio << "\n";
        }
    }
}

static void anularVenta() {
    int id = leerEntero("Numero de la venta que desea anular: ");
    int indiceVenta = indiceVentaPorId(id);
    if (indiceVenta == -1) { cout << "Venta no encontrada.\n"; return; }
    if (ventas[indiceVenta].anulada) { cout << "Esa venta ya fue anulada.\n"; return; }

    if (ventas[indiceVenta].total > calcularCaja()) {
        cout << "No hay dinero suficiente en caja para devolver el importe de esta venta.\n";
        return;
    }
    for (size_t i = 0; i < ventas[indiceVenta].productos.size(); i++) {
        if (indiceProductoPorId(ventas[indiceVenta].productos[i].idProducto) == -1) {
            cout << "No se puede anular: falta un producto del historial en el catalogo.\n";
            return;
        }
    }
    if (!confirmarOperacion("Confirma la anulacion y la devolucion del dinero")) {
        cout << "Operacion cancelada.\n";
        return;
    }

    for (size_t i = 0; i < ventas[indiceVenta].productos.size(); i++) {
        const Detalle& d = ventas[indiceVenta].productos[i];
        int ip = indiceProductoPorId(d.idProducto);
        productos[ip].cantidad += d.cantidad;
        registrarMovimientoInventario(d.idProducto, d.cantidad,
                                     "Entrada", "Anulacion de venta #" + to_string(id));
    }
    agregarMovimientoFinanciero("Gasto", "Devolucion de venta #" + to_string(id),
                                "Anulacion de venta", ventas[indiceVenta].total);
    ventas[indiceVenta].anulada = true;
    cout << "Venta anulada. Se restauraron las existencias y se registro la devolucion.\n";
}

void mostrarMenuVentas() {
    int opcion;
    do {
        cout << "\n===== VENTAS Y CLIENTES =====\n"
             << "1. Registrar cliente\n2. Listar clientes\n3. Buscar cliente\n"
             << "4. Registrar venta\n5. Historial de ventas\n6. Anular venta\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: registrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: buscarCliente(); break;
            case 4: registrarVenta(); break;
            case 5: mostrarHistorialVentas(); break;
            case 6: anularVenta(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
