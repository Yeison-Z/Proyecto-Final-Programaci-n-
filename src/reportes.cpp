#include "reportes.h"
#include "modelos.h"
#include "finanzas.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <utility>

using namespace std;

static int ventasActivas() {
    int cantidad = 0;
    for (size_t i = 0; i < ventas.size(); i++)
        if (!ventas[i].anulada) cantidad++;
    return cantidad;
}

static double totalVentasActivas() {
    double total = 0;
    for (size_t i = 0; i < ventas.size(); i++)
        if (!ventas[i].anulada) total += ventas[i].total;
    return total;
}

static void mostrarResumenGeneral() {
    int unidades = 0;
    for (size_t i = 0; i < productos.size(); i++) unidades += productos[i].cantidad;

    cout << fixed << setprecision(2);
    cout << "\n===== RESUMEN GENERAL =====\n";
    cout << "Productos registrados: " << productos.size() << "\n";
    cout << "Unidades en inventario: " << unidades << "\n";
    cout << "Compras registradas: " << compras.size() << "\n";
    cout << "Ventas activas: " << ventasActivas() << "\n";
    cout << "Ingresos acumulados: " << calcularTotalIngresos() << "\n";
    cout << "Gastos acumulados: " << calcularTotalGastos() << "\n";
    cout << "Dinero en caja: " << calcularCaja() << "\n";
}

static void calcularPrecioPromedio() {
    if (productos.empty()) { cout << "No hay productos para calcular el promedio.\n"; return; }
    double suma = 0;
    for (size_t i = 0; i < productos.size(); i++) suma += productos[i].precioVenta;
    cout << fixed << setprecision(2)
         << "Precio de venta promedio: " << suma / productos.size() << "\n";
}

static void calcularPromedioVentas() {
    int cantidad = ventasActivas();
    if (cantidad == 0) { cout << "No hay ventas activas para calcular el promedio.\n"; return; }
    cout << fixed << setprecision(2)
         << "Importe promedio por venta: " << totalVentasActivas() / cantidad << "\n";
}

static vector<pair<int, int> > calcularUnidadesPorProducto() {
    vector<pair<int, int> > resultado;
    for (size_t i = 0; i < productos.size(); i++)
        resultado.push_back(make_pair(productos[i].id, 0));

    for (size_t i = 0; i < ventas.size(); i++) {
        if (ventas[i].anulada) continue;
        for (size_t j = 0; j < ventas[i].productos.size(); j++) {
            for (size_t k = 0; k < resultado.size(); k++) {
                if (resultado[k].first == ventas[i].productos[j].idProducto) {
                    resultado[k].second += ventas[i].productos[j].cantidad;
                    break;
                }
            }
        }
    }
    return resultado;
}

static string nombreProductoPorId(int id) {
    for (size_t i = 0; i < productos.size(); i++)
        if (productos[i].id == id) return productos[i].nombre;
    return "Producto no disponible";
}

static void mostrarProductoMasVendido() {
    vector<pair<int, int> > datos = calcularUnidadesPorProducto();
    if (datos.empty()) { cout << "No hay productos registrados.\n"; return; }
    int mayor = 0;
    for (size_t i = 0; i < datos.size(); i++)
        if (datos[i].second > mayor) mayor = datos[i].second;
    if (mayor == 0) { cout << "Todavia no se han vendido productos.\n"; return; }
    cout << "Producto(s) mas vendido(s), con " << mayor << " unidades: ";
    for (size_t i = 0; i < datos.size(); i++)
        if (datos[i].second == mayor) cout << nombreProductoPorId(datos[i].first) << " | ";
    cout << "\n";
}

static void mostrarVentasPorProducto() {
    vector<pair<int, int> > datos = calcularUnidadesPorProducto();
    if (datos.empty()) { cout << "No hay productos registrados.\n"; return; }
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < datos.size(); i++) {
        double importe = 0;
        for (size_t j = 0; j < ventas.size(); j++) {
            if (ventas[j].anulada) continue;
            for (size_t k = 0; k < ventas[j].productos.size(); k++) {
                if (ventas[j].productos[k].idProducto == datos[i].first)
                    importe += ventas[j].productos[k].cantidad * ventas[j].productos[k].precio;
            }
        }
        cout << nombreProductoPorId(datos[i].first) << " | Unidades vendidas: "
             << datos[i].second << " | Importe generado: " << importe << "\n";
    }
}

static void mostrarRanking() {
    vector<pair<int, int> > datos = calcularUnidadesPorProducto();
    if (datos.empty()) { cout << "No hay productos para crear un ranking.\n"; return; }
    sort(datos.begin(), datos.end(),
         [](const pair<int, int>& a, const pair<int, int>& b) {
             return a.second > b.second;
         });
    cout << "Ranking por unidades vendidas:\n";
    for (size_t i = 0; i < datos.size(); i++) {
        cout << i + 1 << ". " << nombreProductoPorId(datos[i].first)
             << " - " << datos[i].second << " unidades\n";
    }
}

static void mostrarEstadisticasInventario() {
    int agotados = 0;
    int bajos = 0;
    int disponibles = 0;
    for (size_t i = 0; i < productos.size(); i++) {
        if (productos[i].cantidad == 0) agotados++;
        else if (productos[i].cantidad <= productos[i].minimo) bajos++;
        else disponibles++;
    }
    cout << "Productos agotados: " << agotados << "\n";
    cout << "Productos con existencias bajas: " << bajos << "\n";
    cout << "Productos disponibles por encima del minimo: " << disponibles << "\n";
}

static void calcularRentabilidad() {
    double ingresosVentas = 0;
    double costoProductos = 0;
    for (size_t i = 0; i < ventas.size(); i++) {
        if (ventas[i].anulada) continue;
        for (size_t j = 0; j < ventas[i].productos.size(); j++) {
            ingresosVentas += ventas[i].productos[j].precio * ventas[i].productos[j].cantidad;
            costoProductos += ventas[i].productos[j].costoUnitario * ventas[i].productos[j].cantidad;
        }
    }
    cout << fixed << setprecision(2);
    cout << "Ingresos por ventas activas: " << ingresosVentas << "\n";
    cout << "Costo estimado de los productos vendidos: " << costoProductos << "\n";
    cout << "Rentabilidad bruta estimada: " << ingresosVentas - costoProductos << "\n";
    cout << "Criterio: precio de venta menos costo de adquisicion guardado al registrar cada venta.\n";
}

void mostrarMenuReportes() {
    int opcion;
    do {
        cout << "\n===== REPORTES Y ESTADISTICAS =====\n"
             << "1. Resumen general\n2. Precio promedio de productos\n"
             << "3. Importe promedio de ventas\n4. Producto mas vendido\n"
             << "5. Ventas por producto\n6. Ranking de productos\n"
             << "7. Estadisticas de inventario\n8. Rentabilidad estimada\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: mostrarResumenGeneral(); break;
            case 2: calcularPrecioPromedio(); break;
            case 3: calcularPromedioVentas(); break;
            case 4: mostrarProductoMasVendido(); break;
            case 5: mostrarVentasPorProducto(); break;
            case 6: mostrarRanking(); break;
            case 7: mostrarEstadisticasInventario(); break;
            case 8: calcularRentabilidad(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
