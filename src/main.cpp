#include "menu.h"
#include "modelos.h"
#include <iostream>

using namespace std;

// Definiciones unicas de los datos compartidos por todos los modulos.
vector<Producto> productos;
vector<Proveedor> proveedores;
vector<Cliente> clientes;
vector<Compra> compras;
vector<Venta> ventas;
vector<Movimiento> movimientos;
vector<MovimientoDinero> finanzas;

int main() {
    cout << "==============================================\n";
    cout << " CUMBRES BORRASCOSAS - LIBRO MAYOR DE HEATHCLIFF\n";
    cout << " Sistema basico de gestion empresarial en C++\n";
    cout << "==============================================\n";

    mostrarMenu();
    return 0;
}
