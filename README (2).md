# Online Store Order Desk

**CS212 - Data Structures | Project 21**
Misr University for Science and Technology - College of Information Technology
Registered practical section: 7201

## Team

| Member | University ID |
|---|---|
| Maryam Ashraf Karam Salim | 200080967 |
| Maryam Ahmed Mounir | 200083246 |
| Omar Abdulaziz Ghallab | 200065700 |
| Reham Reyad Mohamed | 200080462 |
| Youssef Hany Abdelmalak | 200082389 |
| Jowairia Mahmoud Abd Elhamid | 200075879 |

## Description

A menu-driven C++ console application for the order desk of a small online store. Customers pick products from a preloaded catalog and place orders; orders are fulfilled in arrival order (FIFO) and recent actions can be undone (LIFO). The program uses four manually implemented data structures (no STL containers) that are updated together so the data stays consistent.

## Data structures

| Structure | Class / struct | Role |
|---|---|---|
| Singly Linked List | `ProductNode` / `ProductList` | Product catalog (insert, remove, search by ID or name, display). Stock is deducted and restored here. |
| Binary Search Tree | `Node` / `OrderBST` | Stores every order keyed by its unique order ID (search, insert, delete, in-order / pre-order / post-order). |
| Circular Queue (array, size 5) | `OrderQueue` | IDs of orders waiting to be fulfilled (FIFO). |
| Stack (array, size 100) | `ActionStack` | Undo history of actions (`CREATE_ORDER`, `UPDATE_STATUS`). |

Only order IDs are kept in the queue and the stack; the full order record exists once, in the BST.

## Build and run

In Visual Studio: open `Source_Code/ConsoleApplication26.slnx`, expand **Source Files** in Solution Explorer and double-click the `.cpp` file to see the code, then press `Ctrl+F5` to run.

From the command line (any C++ compiler; g++ shown):

```
g++ -std=c++11 -o online_store online_store.cpp
./online_store          (Windows: online_store.exe)
```

## Menu

| Group | Options |
|---|---|
| Shopping | 1 Add product to order, 2 Display catalog, 3 Search product |
| Orders | 4 Search order by ID, 5 Delete order, 6 Display orders sorted by ID (in-order), 7 Display orders parent first (pre-order), 8 Display orders children first (post-order) |
| Fulfillment Queue | 9 Fulfill next order, 10 Display waiting orders, 11 Queue status |
| Undo History | 12 Undo last action, 13 Display history, 14 Stack status |
| Admin | 15 Insert product, 16 Delete product |
| | 0 Exit |

## How it works

- **Start-up:** five products are preloaded (Laptop 101, Phone 102, Headset 103, Keyboard 104, Mouse 105) and shown in a welcome banner.
- **Place order (1):** the customer sees the catalog and enters a product ID or name (0 cancels), a quantity (must be positive and within stock) and a one-word customer name. The order ID is generated automatically starting at 1001. Stock is deducted (Linked List), the order is stored (BST), its ID is enqueued (Queue) and `CREATE_ORDER` is pushed (Stack). The order is refused when the queue (5) or the undo stack (100) is full.
- **Fulfill next order (9):** dequeues the oldest ID, sets the order to `Shipped` and pushes `UPDATE_STATUS`.
- **Delete order (5):** a Pending order is removed from the queue and its stock is restored; the order's entries are removed from the undo history and the order is removed from the BST.
- **Undo (12):** undoing `CREATE_ORDER` removes the order from the queue rear, restores the stock and deletes the order from the BST; undoing `UPDATE_STATUS` puts the order back to Pending at the front of the queue.
- **Input validation:** letters or out-of-range menu choices, non-positive or duplicate product IDs, negative price or stock, unknown products and quantities above stock are rejected with a message and the program continues.

## Tests

`Tests/inputs/` holds the input of every test (T01-T14, see `Tests/inputs/README.txt` to re-run them) and `Tests/test_outputs.txt` holds the program output of the 14 tests, all run on the submitted code:

| # | Test | # | Test |
|---|---|---|---|
| T1 | Normal order (place, fulfill) | T8 | FIFO fulfillment |
| T2 | Empty structures | T9 | Exit |
| T3 | Invalid input | T10 | Stock |
| T4 | Duplicate product ID | T11 | Stack full |
| T5 | BST traversals | T12 | Integration |
| T6 | Catalog operations | T13 | Queue full |
| T7 | Undo | T14 | Non-numeric menu input |

Annotated screenshots of these tests and the testing table (input, expected output, actual output, result) are in the project report (section 8).

## Limitations

- Data is kept in memory only and is lost when the program closes.
- The BST is not self-balancing; because order IDs increase, it behaves like a linked list (O(n) search).
- The queue (5) and the undo stack (100) have fixed capacity.
- Product and customer names must be one word.
- There is no separate sorting algorithm: the sorted report is the in-order traversal of the BST (by order ID).

## Files

- `Source_Code/` - the Visual Studio project; the program is a single `.cpp` file
- `Tests/inputs/` - sample input for each test
- `Tests/test_outputs.txt` - program output of the tests
- `Screenshots/` - annotated screenshots used in the report
- `Report.pdf` - project report
- `README.md` - this file
