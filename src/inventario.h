#ifndef INVENTARIO_H
#define INVENTARIO_H

#include <string>

void mostrarMenuInventario();
void registrarMovimientoInventario(int idProducto, int cantidad,
                                   const std::string& tipo,
                                   const std::string& motivo);

#endif
