#ifndef MODELOS_H
#define MODELOS_H

#include <string>
#include <vector>

using namespace std;

struct Producto {
    int id;
    string nombre;
    string categoria;
    double precioCompra;
    double precioVenta;
    int cantidad;
    int minimo;
};

struct Proveedor {
    int id;
    string nombre;
    string contacto;
};

struct Cliente {
    int id;
    string nombre;
    string contacto;
};

struct Detalle {
    int idProducto;
    int cantidad;
    double precio;        // Precio de compra o de venta, segun la operacion.
    double costoUnitario; // Costo de adquisicion al momento de la venta.
};

struct Compra {
    int id;
    int idProveedor;
    vector<Detalle> productos;
    double total;
};

struct Venta {
    int id;
    int idCliente; // 0 significa venta sin cliente registrado.
    vector<Detalle> productos;
    double total;
    bool anulada;
};

struct Movimiento {
    int idProducto;
    int cantidad;
    string tipo;
    string motivo;
};

struct MovimientoDinero {
    string concepto;
    string categoria;
    double importe;
    string tipo; // "Ingreso" o "Gasto".
};

// Los vectores se definen una sola vez en main.cpp.
extern vector<Producto> productos;
extern vector<Proveedor> proveedores;
extern vector<Cliente> clientes;
extern vector<Compra> compras;
extern vector<Venta> ventas;
extern vector<Movimiento> movimientos;
extern vector<MovimientoDinero> finanzas;

#endif
