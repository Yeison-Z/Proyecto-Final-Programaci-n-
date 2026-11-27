# Cumbres Borrascosas — El libro mayor de Heathcliff

Sistema basico de gestion empresarial desarrollado en C++ para ejecutarse en consola. Permite gestionar productos, inventario, compras, ventas, clientes, proveedores, caja y reportes.

## Funcionalidades

- Catalogo: registrar, listar, buscar, modificar, eliminar y filtrar productos.
- Inventario: consultar existencias, entradas, salidas, alertas, valoracion e historial.
- Compras: registrar proveedores y compras con varios productos; actualizar inventario y caja.
- Ventas: registrar clientes y ventas con varios productos; validar existencias, actualizar inventario y anular ventas.
- Finanzas: registrar ingresos y gastos, consultar historial, balance y caja.
- Reportes: resumen, promedios, producto mas vendido, ventas por producto, ranking, inventario y rentabilidad estimada.
- Administracion: consultar el estado de los registros y las reglas basicas.

## Requisitos

- Compilador compatible con C++11 o posterior (por ejemplo, g++).
- Terminal o consola.

## Compilar

Desde la carpeta principal del proyecto:

```bash
g++ -std=c++11 src/*.cpp -o heathcliff
```

En Windows con MinGW:

```bash
g++ -std=c++11 src/*.cpp -o heathcliff.exe
```

## Ejecutar

Linux/macOS:

```bash
./heathcliff
```

Windows:

```bash
heathcliff.exe
```

## Estructura

- `src/main.cpp`: define los datos compartidos e inicia el programa.
- `src/modelos.h`: estructuras de productos, clientes, proveedores, compras, ventas y movimientos.
- `src/menu.*`: menu principal y navegacion.
- `src/productos.*`: catalogo de productos.
- `src/inventario.*`: existencias y movimientos.
- `src/compras.*`: proveedores y compras.
- `src/ventas.*`: clientes y ventas.
- `src/finanzas.*`: ingresos, gastos y caja.
- `src/reportes.*`: estadisticas e informes.
- `src/administracion.*`: estado y reglas generales del sistema.
- `src/validaciones.*`: lectura y validacion de datos.

## Reglas de uso importantes

1. Los datos se guardan en memoria durante la ejecucion y se pierden al cerrar el programa. No hay base de datos ni guardado en archivos.
2. Antes de registrar una compra, registre un ingreso o capital inicial en el modulo Finanzas, porque las compras se descuentan de la caja.
3. Las ventas aumentan la caja automaticamente y descuentan existencias.
4. Las compras aumentan existencias y descuentan la caja automaticamente.
5. Para anular una venta debe haber dinero suficiente para devolver su importe.
6. Para conservar el historial, no se permite eliminar un producto que ya aparece en compras o ventas.

## Reparto del equipo

- Jeason Díaz García: Compras y Proveedores.
- Rowel Rojas Iglesias: Gestión de inventario.
- Yoisbel Sosa Martínez: Administración y Validaciones.
- Maykel Luis Tosca Dorta: Finanzas y Caja.
- Jesús Darío Hernández Ampudia: Menú principal.
- Jose Alejandro Boffil Páez: Reportes y Estadísticas.
- Daylenis Manzano Santana: Gestión de productos.
- Manuel Alejandro Hernández Peralta: Ventas y Clientes (parte 1).
- Jorge Luis Torres Vega: Ventas y Clientes (parte 2).

## Limitaciones

- Los datos no persisten después de cerrar el programa.
- Es una aplicación de consola, sin interfaz gráfica ni base de datos.
- No implementa usuarios autenticados ni permisos reales.

## Uso de inteligencia artificial

Si el equipo utiliza herramientas de IA durante el desarrollo, debe revisar, probar, adaptar y comprender el código, y declarar en esta sección qué herramientas utilizó y para qué tareas, de acuerdo con las instrucciones del docente.
