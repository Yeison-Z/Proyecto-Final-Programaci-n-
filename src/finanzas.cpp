#include "finanzas.h"
#include "modelos.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>

using namespace std;

void agregarMovimientoFinanciero(const string& tipo,
                                 const string& concepto,
                                 const string& categoria,
                                 double importe) {
    MovimientoDinero m;
    m.tipo = tipo;
    m.concepto = concepto;
    m.categoria = categoria;
    m.importe = importe;
    finanzas.push_back(m);
}

double calcularTotalIngresos() {
    double total = 0;
    for (size_t i = 0; i < finanzas.size(); i++)
        if (finanzas[i].tipo == "Ingreso") total += finanzas[i].importe;
    return total;
}

double calcularTotalGastos() {
    double total = 0;
    for (size_t i = 0; i < finanzas.size(); i++)
        if (finanzas[i].tipo == "Gasto") total += finanzas[i].importe;
    return total;
}

double calcularCaja() {
    return calcularTotalIngresos() - calcularTotalGastos();
}

static void registrarIngresoManual() {
    string concepto = leerTexto("Concepto del ingreso: ");
    double importe = leerDouble("Importe: ");
    if (importe <= 0 || !validarPrecio(importe)) {
        cout << "El importe debe ser mayor que cero.\n";
        return;
    }
    agregarMovimientoFinanciero("Ingreso", concepto, "Ingreso adicional", importe);
    cout << "Ingreso registrado. Caja actual: " << fixed << setprecision(2) << calcularCaja() << "\n";
}

static void registrarGastoManual() {
    string concepto = leerTexto("Concepto del gasto: ");
    string categoria = leerTexto("Categoria del gasto: ");
    double importe = leerDouble("Importe: ");
    if (importe <= 0 || !validarPrecio(importe)) {
        cout << "El importe debe ser mayor que cero.\n";
        return;
    }
    if (importe > calcularCaja()) {
        cout << "No hay dinero suficiente en caja para registrar ese gasto.\n";
        return;
    }
    agregarMovimientoFinanciero("Gasto", concepto, categoria, importe);
    cout << "Gasto registrado. Caja actual: " << fixed << setprecision(2) << calcularCaja() << "\n";
}

static void mostrarBalance() {
    cout << fixed << setprecision(2);
    cout << "Total de ingresos: " << calcularTotalIngresos() << "\n";
    cout << "Total de gastos:   " << calcularTotalGastos() << "\n";
    cout << "Dinero en caja:    " << calcularCaja() << "\n";
}

static void mostrarMovimientosDinero() {
    if (finanzas.empty()) { cout << "No hay movimientos financieros.\n"; return; }
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < finanzas.size(); i++) {
        cout << i + 1 << ". " << finanzas[i].tipo
             << " | " << finanzas[i].concepto
             << " | Categoria: " << finanzas[i].categoria
             << " | Importe: " << finanzas[i].importe << "\n";
    }
}

void mostrarMenuFinanzas() {
    int opcion;
    do {
        cout << "\n===== FINANZAS Y CAJA =====\n"
             << "1. Registrar ingreso (incluye capital inicial)\n"
             << "2. Registrar gasto\n3. Consultar balance y caja\n"
             << "4. Historial de movimientos\n0. Volver\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: registrarIngresoManual(); break;
            case 2: registrarGastoManual(); break;
            case 3: mostrarBalance(); break;
            case 4: mostrarMovimientosDinero(); break;
            case 0: break;
            default: cout << "Opcion incorrecta.\n";
        }
    } while (opcion != 0);
}
