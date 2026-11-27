# Wuthering Heights — Heathcliff's Ledger

A basic business management system written in C++ and designed to run in a console. It manages products, inventory, purchases, sales, customers, suppliers, cash and reports.

## Features

- Product catalog: create, list, search, edit, delete and filter products.
- Inventory: view stock, record stock entries and exits, show low-stock alerts, calculate inventory value and view movement history.
- Purchasing: register suppliers and purchases containing multiple products; update inventory and cash.
- Sales: register customers and multi-product sales; validate stock, update inventory and cancel sales.
- Finance: record additional income and expenses, and view transactions, balance and cash.
- Reports: overview, averages, best-selling product, sales by product, ranking, inventory statistics and estimated profitability.
- Administration: view record counts and basic system rules.

## Requirements

- A C++11-compatible compiler or later (for example, g++).
- A terminal or command prompt.

## Build

From the project root folder:

```bash
g++ -std=c++11 src/*.cpp -o heathcliff
```

On Windows with MinGW:

```bash
g++ -std=c++11 src/*.cpp -o heathcliff.exe
```

## Run

Linux/macOS:

```bash
./heathcliff
```

Windows:

```bash
heathcliff.exe
```

## Project structure

- `src/main.cpp`: defines shared data and starts the application.
- `src/modelos.h`: data structures for products, customers, suppliers, purchases, sales and movements.
- `src/menu.*`: main menu and navigation.
- `src/productos.*`: product catalog.
- `src/inventario.*`: stock and inventory movements.
- `src/compras.*`: suppliers and purchases.
- `src/ventas.*`: customers and sales.
- `src/finanzas.*`: income, expenses and cash.
- `src/reportes.*`: statistics and reports.
- `src/administracion.*`: system status and general rules.
- `src/validaciones.*`: input reading and validation.

## Important usage rules

1. Data is stored in memory while the application is running and is lost when it closes. There is no database or file persistence.
2. Before registering a purchase, record income or opening capital in the Finance module because purchases are deducted from cash.
3. Sales automatically increase cash and reduce stock.
4. Purchases automatically increase stock and reduce cash.
5. A sale can only be cancelled when enough cash is available to refund it.
6. To preserve transaction history, a product referenced by a purchase or sale cannot be deleted.

## Team responsibilities

- Jeason Díaz García: Purchases and Supliers.
- Rowel Rojas Iglesias: Inventory management.
- Yoisbel Sosa Martínez: Administration and validation.
- Maykel Luis Tosca Dorta: Finance and Cash.
- Jesús Darío Hernández Ampudia: Main menu.
- Jose Alejandro Boffil Páez: Reports and Statistics.
- Daylenis Manzano Santana: Product management.
- Manuel Alejandro Hernández Peralta: Sales and Customers (part 1).
- Jorge Luis Torres Vega: Sales and Customers (part 2).

## Limitations

- Data does not persist after the program closes.
- This is a console application with no graphical interface or database.
- It does not implement authenticated users or real access permissions.

## Use of AI tools

If the team uses AI tools during development, it must review, test, adapt and understand the code, and state in this section which tools were used and for what tasks, following the instructor's requirements.
