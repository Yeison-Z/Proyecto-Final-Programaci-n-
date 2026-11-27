#ifndef FINANZAS_H
#define FINANZAS_H

#include <string>

void mostrarMenuFinanzas();
void agregarMovimientoFinanciero(const std::string& tipo,
                                 const std::string& concepto,
                                 const std::string& categoria,
                                 double importe);
double calcularTotalIngresos();
double calcularTotalGastos();
double calcularCaja();

#endif
