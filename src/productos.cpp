#include "productos.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

static string minusculas(string texto) {
    for (size_t i = 0; i < texto.size(); i++) {
        texto[i] = static_cast<char>(tolower(static_cast<unsigned char>(texto[i])));
    }
    return texto;
}

int indiceProductoPorId(int id) {
    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

static void registrarProducto() {
    Producto p;
    p.id = leerEntero("Identificador: ");

    if (p.id <= 0 || indiceProductoPorId(p.id) != -1) {
        cout << "El identificador debe ser positivo y no estar repetido.\n";
        return;
    }

    p.nombre = leerTexto("Nombre: ");
    p.categoria = leerTexto("Categoria: ");
    p.precioCompra = leerDouble("Precio de compra: ");
    p.precioVenta = leerDouble("Precio de venta: ");
    p.cantidad = leerEntero("Cantidad inicial: ");
    p.minimo = leerEntero("Existencia minima para alerta: ");

    if (!validarPrecio(p.precioCompra) || !validarPrecio(p.precioVenta) ||
        !validarCantidad(p.cantidad) || !validarCantidad(p.minimo)) {
        cout << "No se registro: precios y cantidades no pueden ser negativos.\n";
        return;
    }

    productos.push_back(p);
    cout << "Producto registrado correctamente.\n";
}

static void listarProductos() {
    if (productos.empty()) {
        cout << "No hay productos registrados.\n";
        return;
    }

    cout << "\nID  Nombre                 Categoria             Compra     Venta     Stock\n";
    cout << "----------------------------------------------------------------------------\n";
    for (size_t i = 0; i < productos.size(); i++) {
        cout << left << setw(4) << productos[i].id
             << setw(23) << productos[i].nombre.substr(0, 21)
             << setw(22) << productos[i].categoria.substr(0, 20)
             << right << fixed << setprecision(2)
             << setw(10) << productos[i].precioCompra
             << setw(10) << productos[i].precioVenta
             << setw(8) << productos[i].cantidad << "\n";
    }
}

static void buscarProducto() {
    if (productos.empty()) {
        cout << "No hay productos para buscar.\n";
        return;
    }

    cout << "1. Buscar por identificador\n2. Buscar por nombre\n";
    int opcion = leerEntero("Opcion: ");

    if (opcion == 1) {
        int id = leerEntero("ID del producto: ");
        int indice = indiceProductoPorId(id);
        if (indice == -1) {
            cout << "No existe un producto con ese ID.\n";
        } else {
            const Producto& p = productos[indice];
            cout << "ID: " << p.id << " | Nombre: " << p.nombre
                 << " | Categoria: " << p.categoria
                 << " | Compra: " << p.precioCompra
                 << " | Venta: " << p.precioVenta
                 << " | Stock: " << p.cantidad << "\n";
        }
    } else if (opcion == 2) {
        string nombre = minusculas(leerTexto("Nombre o parte del nombre: "));
        bool encontrado = false;
        for (size_t i = 0; i < productos.size(); i++) {
            if (minusculas(productos[i].nombre).find(nombre) != string::npos) {
                cout << "ID: " << productos[i].id << " | " << productos[i].nombre
                     << " | Stock: " << productos[i].cantidad << "\n";
                encontrado = true;
            }
        }
        if (!encontrado) cout << "No se encontraron coincidencias.\n";
    } else {
        cout << "Opcion incorrecta.\n";
    }
}

static void modificarProducto() {
    int id = leerEntero("ID del producto que desea modificar: ");
    int indice = indiceProductoPorId(id);
    if (indice == -1) {
        cout << "Producto no encontrado.\n";
        return;
    }

    Producto& p = productos[indice];
    cout << "1. Nombre\n2. Categoria\n3. Precio de compra\n4. Precio de venta\n";
    int opcion = leerEntero("Que desea modificar: ");

    if (opcion == 1) {
        p.nombre = leerTexto("Nuevo nombre: ");
    } else if (opcion == 2) {
        p.categoria = leerTexto("Nueva categoria: ");
    } else if (opcion == 3) {
        double precio = leerDouble("Nuevo precio de compra: ");
        if (!validarPrecio(precio)) { cout << "Precio no valido.\n"; return; }
        p.precioCompra = precio;
    } else if (opcion == 4) {
        double precio = leerDouble("Nuevo precio de venta: ");
        if (!validarPrecio(precio)) { cout << "Precio no valido.\n"; return; }
        p.precioVenta = precio;
    } else {
        cout << "Opcion incorrecta.\n";
        return;
    }
    cout << "Producto modificado correctamente.\n";
}

static bool productoTieneHistorial(int id) {
    for (size_t i = 0; i < compras.size(); i++) {
        for (size_t j = 0; j < compras[i].productos.size(); j++)
            if (compras[i].productos[j].idProducto == id) return true;
    }
    for (size_t i = 0; i < ventas.size(); i++) {
        for (size_t j = 0; j < ventas[i].productos.size(); j++)
            if (ventas[i].productos[j].idProducto == id) return true;
    }
    return false;
}

static void eliminarProducto() {
    int id = leerEntero("ID del producto que desea eliminar: ");
    int indice = indiceProductoPorId(id);
    if (indice == -1) {
        cout << "Producto no encontrado.\n";
        return;
    }
    if (productoTieneHistorial(id)) {
        cout << "No se puede eliminar: el producto aparece en compras o ventas historicas.\n";
        cout << "Puede modificarlo o mantenerlo en el catalogo para conservar el historial.\n";
        return;
    }
    if (!confirmarOperacion("Confirma que desea eliminar el producto")) {
        cout << "Operacion cancelada.\n";
        return;
    }
    productos.erase(productos.begin() + indice);
    cout << "Producto eliminado.\n";
}

static void filtrarProductos() {
    if (productos.empty()) {
        cout << "No hay productos registrados.\n";
        return;
    }
    cout << "1. Filtrar por categoria\n2. Filtrar por precio maximo\n";
    int opcion = leerEntero("Opcion: ");
    bool encontrado = false;

    if (opcion == 1) {
        string categoria = minusculas(leerTexto("Categoria: "));
        for (size_t i = 0; i < productos.size(); i++) {
            if (minusculas(productos[i].categoria) == categoria) {
                cout << productos[i].id << " - " << productos[i].nombre
                     << " - " << productos[i].precioVenta << "\n";
                encontrado = true;
            }
        }
    } else if (opcion == 2) {
        double maximo = leerDouble("Precio maximo: ");
        if (!validarPrecio(maximo)) { cout << "Precio no valido.\n"; return; }
        for (size_t i = 0; i < productos.size(); i++) {
            if (productos[i].precioVenta <= maximo) {
                cout << productos[i].id << " - " << productos[i].nombre
                     << " - " << productos[i].precioVenta << "\n";
                encontrado = true;
            }
        }
    } else {
        cout << "Opcion incorrecta.\n";
        return;
    }
    if (!encontrado) cout << "No hay productos que cumplan el criterio.\n";
}

void mostrarMenuProductos() {
    int opcion;
    do {
        cout << "\n===== GESTION DE PRODUCTOS =====\n"
             << "1. Registrar producto\n2. Listar productos\n3. Buscar producto\n"
             << "4. Modificar producto\n5. Eliminar producto\n6. Filtrar productos\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: registrarProducto(); break;
            case 2: listarProductos(); break;
            case 3: buscarProducto(); break;
            case 4: modificarProducto(); break;
            case 5: eliminarProducto(); break;
            case 6: filtrarProductos(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
