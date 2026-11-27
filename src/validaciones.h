#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>
using namespace std;

int leerEntero(const string& mensaje);
double leerDouble(const string& mensaje);
string leerTexto(const string& mensaje);
bool validarCantidad(int cantidad);
bool validarPrecio(double precio);
bool validarTexto(const string& texto);
bool confirmarOperacion(const string& mensaje);

#endif
