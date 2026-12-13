# Canteen Management System

A simple console based application written in **C** to manage daily canteen work:
food menu, customer orders, bills and sales records.
This is my first project, made for **BCAIT I Semester**.

## Features
- **Menu management** - add, view, update and delete food items (ID, name, price, stock)
- **Order and billing** - choose items and quantity, the bill is calculated automatically and stock is reduced
- **Sales report** - every bill is saved in a file; view today's sales and total earnings
- **Admin login and search** - password protected admin menu, search items by ID or name

## Tools Used
| Item | Used |
|------|------|
| Language | C |
| Database | File handling (binary files) |
| Editor | Visual Studio Code |
| Compiler | GCC |
| OS | Windows |

## How to Run
1. Install GCC (MinGW on Windows) and check with `gcc --version`
2. Open a terminal in the project folder
3. Compile:
   ```
   gcc main.c -o cms
   ```
4. Run:
   ```
   cms          (Windows)
   ./cms        (Linux / Mac)
   ```

**Default admin password:** `admin123` (you can change `ADMIN_PASSWORD` in `main.c`)

## Files
- `main.c` - full source code
- `menu.dat` - created automatically, stores food items
- `sales.dat` - created automatically, stores sales records

## Concepts Used
Structures, arrays, functions, loops, switch-case, string handling and file handling.

## Group Members
- Pabit Chaudhary (KCC392026)
- Rajan Chaurasiya (KCC322026)
- Yubraj Saud (KCC522026)

## Future Scope
Graphical interface, QR payment and database support.
