# Mini Factory – Complete Project Flow

## 1. Project idea

Mini Factory is a simple C++ terminal program. It simulates a factory that receives production orders, processes them in the order they arrive, saves completed orders, and shows production totals.

The program uses only C++ structs, fixed arrays, functions, `if / else`, loops, and a `switch`-style menu flow implemented with `if / else if`.

## 2. Project files

```text
MiniFactory/
|
|-- main.cpp       Main menu; creates the arrays and connects the modules
|-- Queue.h        Order structure and Circular Queue functions
|-- Products.h     Product structure, product array, Linear Search, Selection Sort
|-- Completed.h    CompletedRecord structure and completed-record array functions
|-- PROJECT_FLOW.md  This explanation file
```

Each module file contains its data structure and the functions that work on it. The main file calls those functions.

## 3. Data structures required by the project

### A. Circular Queue – pending orders

The waiting orders are stored in a fixed-size Circular Queue.

- `front`: position of the oldest order.
- `rear`: position where the newest order was added.
- `count`: number of orders currently waiting.
- `items`: fixed array that stores the orders.

The queue follows FIFO (First In, First Out): the first order added is the first order processed.

Why Circular Queue? When an order is removed, the `front` moves forward. When a new order is added, `rear` moves forward. The `% MAX_PENDING_ORDERS` operation makes the indexes return to the beginning of the array when they reach its end. This reuses empty positions without shifting every order.

Main queue functions in `Queue.h`:

- `initializeQueue`: sets the queue to empty.
- `isQueueEmpty`: checks whether there are no waiting orders.
- `isQueueFull`: checks whether the queue reached its capacity.
- `enqueue`: inserts a new order at the rear.
- `dequeue`: removes the oldest order from the front.
- `displayPendingOrders`: displays orders in FIFO order.

### B. Fixed Product Array – product totals

`Product products[MAX_PRODUCTS]` stores the available products. Each Product contains:

- `productID`
- `productName`
- `totalProduced`

After an order is processed, its quantity is added to that product's `totalProduced`.

Main functions in `Products.h`:

- `initializeProducts`: adds the three sample products.
- `searchProductByID`: uses Linear Search to find a product.
- `updateProductTotal`: adds a completed quantity to the product total.
- `displayProducts`: displays the products and their totals.
- `selectionSortByQuantity`: sorts products from highest total produced to lowest.

### C. Fixed Completed Records Array

`CompletedRecord completedRecords[MAX_COMPLETED_RECORDS]` stores each order after it has been processed.

Each record contains the order ID, product ID, product name, and completed quantity.

Main functions in `Completed.h`:

- `addCompletedRecord`: saves one completed order in the next free array position.
- `displayCompletedOrders`: displays all completed orders.

No Linked List is used. The project overview specifies fixed arrays for completed records and product totals, and a FIFO queue for pending orders. A Circular Queue is enough for the pending orders, so adding a Linked List would add complexity without satisfying an extra requirement.

## 4. Complete program flow

```text
                 START
                   |
                   v
       Initialize Circular Queue
       Initialize Product Array
       Set completedCount = 0
       Set nextOrderID = 1
                   |
                   v
                MAIN MENU
                   |
       User chooses an operation
                   |
       +-----------+------------+
       |           |            |
       v           v            v
    Add Order  Process Order  Search / Sort
       |           |            |
       v           v            v
  Check queue   Check queue   Use Product
  is not full   is not empty  Array algorithms
       |           |
       v           v
  Find Product  Dequeue oldest
  using Linear  order (FIFO)
  Search           |
       |           v
       v       Update product total
  Validate qty      |
       |            v
       v       Save Completed Record
  Enqueue order     |
       |            v
       +------> Return to Menu
                   |
                   v
             User chooses 0
                   |
                   v
                  END
```

## 5. What happens when the user adds an order?

1. The program checks whether the Circular Queue is full.
2. It displays the product list.
3. The user enters a Product ID.
4. `searchProductByID` checks the product array one by one (Linear Search).
5. The user enters a positive quantity.
6. The program creates an Order with a new Order ID.
7. `enqueue` places the order at the rear of the Circular Queue.
8. The order waits until it reaches the front.

## 6. What happens when the user processes an order?

1. The program checks that the queue is not empty.
2. It checks that the Completed Records array has free space.
3. `dequeue` removes the oldest order from the front.
4. The program finds the related product using Linear Search.
5. `updateProductTotal` adds the order quantity to that product's total.
6. `addCompletedRecord` saves the order in the Completed Records array.
7. The program prints a completion message.

Example:

- Order 1: Product 101 (Laptop), quantity 10.
- Order 2: Product 103 (Mouse), quantity 5.

When Process Next Order is selected, Order 1 is processed first because the queue follows FIFO. Laptop's total becomes 10, and Order 1 is saved in Completed Records.

## 7. Searching and sorting

### Linear Search

The program compares the entered Product ID with each product ID, starting from index 0. It returns the matching index. If no product matches, it returns `-1`.

Time complexity: `O(n)`.

### Selection Sort

The program searches for the product with the largest `totalProduced` value and puts it at the current position. It repeats this until the array is sorted from highest production to lowest.

Time complexity: `O(n^2)`.

## 8. Team module split (3 members)

- Member 1: `Queue.h` – Order structure, Circular Queue, enqueue, dequeue, and pending-order display.
- Member 2: `Products.h` – Product structure, product array, Linear Search, Selection Sort, and product-total update.
- Member 3: `Completed.h` and `main.cpp` – Completed Records and Main Menu / integration.

All members should understand the complete flow and be ready to explain the other modules.

## 9. Compile and run

Open Terminal in the project folder and compile:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o MiniFactory
```

Run on macOS / Linux:

```bash
./MiniFactory
```

For Windows MinGW, compile to `MiniFactory.exe` and run `MiniFactory.exe`.

## 10. Design choices

- Pending Circular Queue capacity: 20 orders.
- Completed Records capacity: 50 records.
- Initial products: Laptop (101), Keyboard (102), Mouse (103).
- These capacities and sample products are implementation choices; the project overview table does not specify exact capacities or product names.
- The program is terminal-based. It does not need GUI, database, `vector`, STL `queue`, or Linked List.
