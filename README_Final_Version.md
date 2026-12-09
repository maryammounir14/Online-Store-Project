# Online Store Order Desk (CS212 - Project 21)

A menu-driven C++ console application that manages products and orders using a manually implemented Linked List, Binary Search Tree, Circular Queue and Stack.

## Setup
- Windows with Visual Studio (workload: "Desktop development with C++"), or any C++ compiler such as g++.
- Source code: `Source_Code/ConsoleApplication15/ConsoleApplication15.cpp`
- No data files are needed. Data is kept in memory only.

## Compile and Run

### Visual Studio
1. Open `Source_Code/ConsoleApplication15.sln` in Visual Studio.
2. Build with `Ctrl+Shift+B`.
3. Run with `Ctrl+F5`.

### g++
```
g++ -std=c++17 Source_Code/ConsoleApplication15/ConsoleApplication15.cpp -o orderdesk
./orderdesk
```

## Usage
Type the option number and press Enter.

| No. | Option | No. | Option |
|---|---|---|---|
| 1 | Add product | 10 | Search order by ID |
| 2 | Remove product | 11 | Display orders (traversals) |
| 3 | Update product | 12 | Remove finished order record |
| 4 | Search product | 13 | Undo last action |
| 5 | Display catalog | 14 | Show undo history |
| 6 | Place order | 15 | Sort orders |
| 7 | Fulfill next order | 16 | View waiting queue |
| 8 | Cancel order | 17 | System status |
| 9 | Change order quantity | 18 | Clear undo history |
| 0 | Exit | | |

The catalog starts with products 101 (Laptop), 102 (Mouse), 103 (Keyboard) and 104 (Headphones).

### Quick example
1. `5` to display the catalog.
2. `6` to place an order: order ID `1`, customer `Ali`, product `101`, quantity `2`.
3. `16` to view the waiting queue.
4. `7` to fulfill the order.
5. `13` to undo the fulfillment.

## Limits
- Waiting queue: 10 orders.
- Undo history: 100 actions. Clear it with option `18` when full.

## Folder Structure
```
Source_Code/   C++ source and project files
Report/        project_report.pdf
Screenshots/   labeled screenshots
Tests/         test cases and actual outputs
README.md
```
