<div align="center">

# 🍽️ Canteen Management System

### A simple console based application in C to manage menu, orders, bills and sales

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Compiler](https://img.shields.io/badge/Compiler-GCC-orange?style=for-the-badge&logo=gnu&logoColor=white)
![Editor](https://img.shields.io/badge/Editor-VS%20Code-007ACC?style=for-the-badge&logo=visualstudiocode&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed-success?style=for-the-badge)

🎓 **BCAIT I Semester Project**

</div>

---

## 📖 About The Project

The **Canteen Management System (CMS)** helps a canteen to handle its daily work without paper.
It manages the **food menu, customer orders, bills and sales records** using a simple text menu.

All data is saved in **binary files**, so records stay safe even after the program is closed.

> 💡 No internet, no graphics, no extra software. Just a basic computer and a C compiler.

---

## ❓ Problem We Solve

| 😟 Problem | ✅ Our Solution |
|-----------|----------------|
| Writing bills on paper is slow and causes mistakes | Bill is **calculated automatically** |
| Hard to update prices and check stock | Add, update and delete items in **one place** |
| Daily sales records can get lost | Sales are **saved in a file** and shown as a report |

---

## ✨ Features

| | Feature | Description |
|---|---------|-------------|
| 🍔 | **Menu Management** | Add, view, update and delete food items with price and stock |
| 🧾 | **Order & Billing** | Select items and quantity, total bill is calculated automatically |
| 📦 | **Stock Control** | Stock reduces after every order, and out-of-stock items are blocked |
| 📊 | **Sales Report** | View all bills, today's sales and total earnings |
| 🔐 | **Admin Login** | Password protected admin menu (3 attempts only) |
| 🔍 | **Search** | Find items quickly by **ID** or **name** (even part of the name) |
| 💾 | **File Handling** | Data stays safe in `menu.dat` and `sales.dat` |

---

## 🖥️ Screenshots

### 🏠 Main Menu
```text
=====================================
      CANTEEN MANAGEMENT SYSTEM
=====================================
1. View menu
2. Search item
3. Place order and get bill
4. Admin login
0. Exit
Enter choice:
```

### 📋 Food Menu
```text
ID    Name                           Price      Stock
-------------------------------------------------------
101   Samosa                         20.00      48
102   Momo                           120.00     29
103   Tea                            15.00      100
```

### 🧾 Bill
```text
=======================================
            CANTEEN BILL
=======================================
Bill No: 1        Date: 2026-12-13
---------------------------------------
Item                 Qty   Price    Amount
---------------------------------------
Samosa               2     20.00    40.00
Momo                 1     120.00   120.00
---------------------------------------
TOTAL:                        160.00
=======================================
      Thank you! Visit again.
```

### 📊 Sales Report
```text
--- Sales Report ---
Bill No  Date         Total
--------------------------------
1        2026-12-13   160.00
--------------------------------
Today (2026-12-13): 1 bills, total earning = 160.00
All time  : 1 bills, total earning = 160.00
```

---

## 🔄 How It Works

```mermaid
flowchart TD
    A([🚀 Start Program]) --> B[Main Menu]
    B --> C[📋 View Menu]
    B --> D[🔍 Search Item]
    B --> E[🧾 Place Order]
    B --> F[🔐 Admin Login]
    E --> G[Calculate Bill + Reduce Stock]
    G --> H[(💾 Save Sale in sales.dat)]
    F -->|Correct password| I[Admin Menu]
    F -->|3 wrong attempts| B
    I --> J[Add / Update / Delete Item]
    I --> K[📊 Sales Report]
    J --> L[(💾 Save in menu.dat)]
    B --> M([👋 Exit])
```

---

## 🛠️ Tech Stack

| Category | Used |
|----------|------|
| 💻 Programming Language | C |
| 🗄️ Database | File Handling (binary files) |
| ✏️ Development Tool | Visual Studio Code |
| ⚙️ Compiler | GCC (GNU Compiler Collection) |
| 🪟 Operating System | Windows |

---

## 🚀 How To Run

**1️⃣ Install GCC** (MinGW on Windows) and check it:
```bash
gcc --version
```

**2️⃣ Download the project**
```bash
git clone https://github.com/pabit28/canteen-management-system.git
cd canteen-management-system
```
Or click **Code → Download ZIP** and extract it.

**3️⃣ Compile**
```bash
gcc main.c -o cms
```

**4️⃣ Run**
```bash
cms          # Windows
./cms        # Linux / Mac
```

> 🔑 **Default admin password:** `admin123`
> You can change it from `ADMIN_PASSWORD` in `main.c`.

---

## 📁 Project Structure

```text
canteen-management-system/
├── 📄 main.c        → full source code
├── 📘 README.md     → project documentation
├── 📜 LICENSE       → MIT license
├── 🚫 .gitignore    → files Git should ignore
├── 💾 menu.dat      → food items (created automatically)
└── 💾 sales.dat     → sales records (created automatically)
```

---

## 📚 C Concepts Used

![Structures](https://img.shields.io/badge/-Structures-blue?style=flat-square)
![Arrays](https://img.shields.io/badge/-Arrays-blue?style=flat-square)
![Functions](https://img.shields.io/badge/-Functions-blue?style=flat-square)
![Loops](https://img.shields.io/badge/-Loops-blue?style=flat-square)
![Switch Case](https://img.shields.io/badge/-Switch%20Case-blue?style=flat-square)
![Strings](https://img.shields.io/badge/-String%20Handling-blue?style=flat-square)
![File Handling](https://img.shields.io/badge/-File%20Handling-blue?style=flat-square)

---

## 🗓️ Project Timeline (8 Weeks)

| Task | W1 | W2 | W3 | W4 | W5 | W6 | W7 | W8 |
|------|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| Requirement Analysis | 🟩 | | | | | | | |
| Design (Flowchart & Algorithm) | | 🟩 | | | | | | |
| Menu & Item Module | | | 🟩 | | | | | |
| Order & Billing Module | | | | 🟩 | | | | |
| File Handling & Reports | | | | | 🟩 | | | |
| Testing & Debugging | | | | | | 🟩 | 🟩 | |
| Documentation & Presentation | | | | | | | | 🟩 |

---

## 🔮 Future Scope

- 🖼️ Graphical User Interface (GUI)
- 📱 QR code payment
- 🗃️ Real database support (MySQL / SQLite)
- 👥 Multiple user roles (admin, cashier)

---

## 👨‍💻 Team Members

| Name | Roll No. |
|------|----------|
| **Pabit Chaudhary** | KCC392026 |
| **Rajan Chaurasiya** | KCC322026 |
| **Yubraj Saud** | KCC522026 |

🎓 **BCAIT I Semester**

---

## 📄 License

This project is licensed under the **MIT License**.

---

<div align="center">

⭐ **If you like this project, give it a star!** ⭐

Made with ❤️ by BCAIT students

</div>
