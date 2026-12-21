# Reverse Logistics CLI

A command-line application written in C to simulate reverse logistics workflows,
including product returns, warehouse optimization, and resale prediction.

## Features
- Menu-driven CLI interface
- Warehouse selection using Dijkstra’s Algorithm
- Return classification logic
- Resale price prediction using K-means clustering
- Modular C architecture with headers and source separation
- Makefile-based build system

## Tech Stack
- C
- Makefile
- macOS/Linux CLI

## Project Structure

```
bin/        # Compiled executable (created by make)
src/        # Source files
include/    # Header files
data/       # Input datasets (sample data)
```

## How to Build and Run

```bash
make
./bin/reverse_logistics_cli
```

To remove build files:

```bash
make clean
```

## Usage

| Option | What it does | Input |
|---|---|---|
| 1. List Products | Shows all products with price, stock and warehouse | – |
| 2. List Customers | Shows all customers with their location | – |
| 3. List Warehouses | Shows all warehouses with capacity and cost per unit | – |
| 4. Find Best Warehouse | Finds the best warehouse for a customer using Dijkstra's algorithm, weighing Haversine distance and warehouse cost per unit | Customer ID (1–20) |
| 5. Classify Return | Recommends what to do with a returned product | Return reason, and condition if defective |
| 6. Predict Resale Price | Estimates resale value with K-means clustering | Original price and condition score (0.0–1.0) |
| 7. Exit | Quits the program | – |

**Return classification rules** (input is case-sensitive):

| Return reason | Condition | Recommended action |
|---|---|---|
| `Defective` | `Damaged` | Refurbish |
| `Defective` | `Broken` | Recycle |
| `Defective` | anything else | Refurbish |
| `Minor Issue` | – | Resell at Discount |
| `Customer Remorse` | – | Resell at Original Price |
| anything else | – | Manual Inspection Required |

### Example

```
Enter your choice: 4
Enter Customer ID: 3
Best Warehouse using Dijkstra's Algorithm:
ID: 1 | Name: Warehouse A | Location: Delhi

Enter your choice: 6
Enter the product's original price: 10000
Enter the product's condition score (0.0 to 1.0): 0.7
Predicted Resale Price using K-means Clustering: ₹7266.67
```

Invalid input (letters instead of numbers, out-of-range scores) is rejected with a message
instead of crashing.

## Sample Interface

```
=======================================
 Reverse Logistics CLI Interface
=======================================
1. List Products
2. List Customers
3. List Warehouses
4. Find Best Warehouse (Dijkstra's Algorithm)
5. Classify Return
6. Predict Resale Price (K-means Clustering)
7. Exit
```

## Data

The CSV files in `data/` contain fictional sample data for demonstration only.

## Purpose

This project was built to practice systems programming concepts in C and to apply
core algorithms such as Dijkstra’s shortest path and K-means clustering to a
real-world inspired reverse logistics use case.
