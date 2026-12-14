/* This is source code of Canteen Management System (CMS) thsts helps to manage the daily canteen tasks.
C Programming language is used for this project.
This code is written by pabit,yubraj,rajan. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_ORDER 20
#define MENU_FILE "menu.dat"
#define SALES_FILE "sales.dat"
#define ADMIN_PASSWORD "admin123"

/* ---------- Structures ---------- */

struct Item {
    int id;
    char name[30];
    float price;
    int stock;
};

struct Sale {
    int billNo;
    char date[15];   /* format: YYYY-MM-DD */
    float total;
};

/* ---------- Global data ---------- */

struct Item menu[MAX_ITEMS];
int itemCount = 0;

/* ---------- Small helper functions for input ---------- */

int readInt(void) {
    char line[50];
    int value;
    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL) exit(0);
        if (sscanf(line, "%d", &value) == 1) {
            return value;
        }
        printf("Invalid input. Enter a number: ");
    }
}

float readFloat(void) {
    char line[50];
    float value;
    while (1) {
        if (fgets(line, sizeof(line), stdin) == NULL) exit(0);
        if (sscanf(line, "%f", &value) == 1) {
            return value;
        }
        printf("Invalid input. Enter a number: ");
    }
}

void readText(char text[], int size) {
    if (fgets(text, size, stdin) == NULL) exit(0);
    text[strcspn(text, "\n")] = '\0';   /* remove the newline */
}

void pressEnter(void) {
    printf("\nPress Enter to continue...");
    char temp[10];
    fgets(temp, sizeof(temp), stdin);
}

void getToday(char today[]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(today, 15, "%Y-%m-%d", t);
}

/* ---------- File handling ---------- */

void loadMenu(void) {
    FILE *fp = fopen(MENU_FILE, "rb");
    if (fp == NULL) {
        itemCount = 0;      /* file does not exist yet */
        return;
    }
    itemCount = fread(menu, sizeof(struct Item), MAX_ITEMS, fp);
    fclose(fp);
}

void saveMenu(void) {
    FILE *fp = fopen(MENU_FILE, "wb");
    if (fp == NULL) {
        printf("Error: could not save menu file!\n");
        return;
    }
    fwrite(menu, sizeof(struct Item), itemCount, fp);
    fclose(fp);
}

void saveSale(struct Sale s) {
    FILE *fp = fopen(SALES_FILE, "ab");   /* ab = append binary */
    if (fp == NULL) {
        printf("Error: could not save sales file!\n");
        return;
    }
    fwrite(&s, sizeof(struct Sale), 1, fp);
    fclose(fp);
}

int countSales(void) {
    FILE *fp = fopen(SALES_FILE, "rb");
    struct Sale s;
    int count = 0;
    if (fp == NULL) return 0;
    while (fread(&s, sizeof(struct Sale), 1, fp) == 1) {
        count++;
    }
    fclose(fp);
    return count;
}

//  Menu helper functions

int findItemById(int id) {
    for (int i = 0; i < itemCount; i++) {
        if (menu[i].id == id) return i;
    }
    return -1;   // not found
}

// make a copy of text in lowercase (used for searching)
void toLowerCopy(char dest[], const char src[]) {
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        dest[i] = tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

void displayMenu(void) {
    if (itemCount == 0) {
        printf("\nThe menu is empty.\n");
        return;
    }
    printf("\n%-5s %-30s %-10s %-6s\n", "ID", "Name", "Price", "Stock");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%-5d %-30s %-10.2f %-6d\n",
               menu[i].id, menu[i].name, menu[i].price, menu[i].stock);
    }
}

// Menu management (admin) 

void addItem(void) {
    struct Item item;

    if (itemCount >= MAX_ITEMS) {
        printf("Menu is full!\n");
        return;
    }

    printf("\n--- Add New Item ---\n");
    printf("Enter item ID: ");
    item.id = readInt();
    if (findItemById(item.id) != -1) {
        printf("An item with this ID already exists!\n");
        return;
    }

    printf("Enter item name: ");
    readText(item.name, sizeof(item.name));

    printf("Enter price: ");
    item.price = readFloat();

    printf("Enter stock quantity: ");
    item.stock = readInt();

    menu[itemCount] = item;
    itemCount++;
    saveMenu();
    printf("Item added successfully!\n");
}

void updateItem(void) {
    int id, index;

    printf("\n--- Update Item ---\n");
    printf("Enter item ID to update: ");
    id = readInt();

    index = findItemById(id);
    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    printf("Current: %s, Price %.2f, Stock %d\n",
           menu[index].name, menu[index].price, menu[index].stock);

    printf("Enter new name: ");
    readText(menu[index].name, sizeof(menu[index].name));
    printf("Enter new price: ");
    menu[index].price = readFloat();
    printf("Enter new stock: ");
    menu[index].stock = readInt();

    saveMenu();
    printf("Item updated successfully!\n");
}

void deleteItem(void) {
    int id, index;

    printf("\n--- Delete Item ---\n");
    printf("Enter item ID to delete: ");
    id = readInt();

    index = findItemById(id);
    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    for (int i = index; i < itemCount - 1; i++) {
        menu[i] = menu[i + 1];
    }
    itemCount--;

    saveMenu();
    printf("Item deleted successfully!\n");
}

// Search

void searchItem(void) {
    int choice;
    int found = 0;

    printf("\n--- Search Item ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    choice = readInt();

    if (choice == 1) {
        printf("Enter item ID: ");
        int id = readInt();
        int index = findItemById(id);
        if (index == -1) {
            printf("Item not found!\n");
        } else {
            printf("\nID: %d\nName: %s\nPrice: %.2f\nStock: %d\n",
                   menu[index].id, menu[index].name,
                   menu[index].price, menu[index].stock);
        }
    } else if (choice == 2) {
        char word[30], lowerWord[30], lowerName[30];
        printf("Enter item name (or part of it): ");
        readText(word, sizeof(word));
        toLowerCopy(lowerWord, word);

        printf("\n%-5s %-30s %-10s %-6s\n", "ID", "Name", "Price", "Stock");
        printf("-------------------------------------------------------\n");
        for (int i = 0; i < itemCount; i++) {
            toLowerCopy(lowerName, menu[i].name);
            if (strstr(lowerName, lowerWord) != NULL) {
                printf("%-5d %-30s %-10.2f %-6d\n",
                       menu[i].id, menu[i].name, menu[i].price, menu[i].stock);
                found = 1;
            }
        }
        if (!found) {
            printf("No item found with that name.\n");
        }
    } else {
        printf("Invalid choice!\n");
    }
}

// Order and billing 

void takeOrder(void) {
    int orderIds[MAX_ORDER];
    int orderQty[MAX_ORDER];
    int orderCount = 0;
    float grandTotal = 0;

    if (itemCount == 0) {
        printf("\nMenu is empty. Ask the admin to add items first.\n");
        return;
    }

    displayMenu();
    printf("\n--- New Order ---\n");
    printf("(Enter item ID, or 0 to finish the order)\n");

    while (orderCount < MAX_ORDER) {
        printf("\nItem ID: ");
        int id = readInt();
        if (id == 0) break;

        int index = findItemById(id);
        if (index == -1) {
            printf("Item not found!\n");
            continue;
        }

        printf("Quantity: ");
        int qty = readInt();
        if (qty <= 0) {
            printf("Quantity must be at least 1.\n");
            continue;
        }

        // stock already reserved for this item in the current order
        int alreadyOrdered = 0;
        for (int i = 0; i < orderCount; i++) {
            if (orderIds[i] == id) alreadyOrdered += orderQty[i];
        }
        if (qty + alreadyOrdered > menu[index].stock) {
            printf("Sorry, only %d of %s available.\n",
                   menu[index].stock - alreadyOrdered, menu[index].name);
            continue;
        }

        orderIds[orderCount] = id;
        orderQty[orderCount] = qty;
        orderCount++;
        printf("Added: %s x %d\n", menu[index].name, qty);
    }

    if (orderCount == 0) {
        printf("No items ordered.\n");
        return;
    }

   // print bill
    char today[15];
    getToday(today);
    int billNo = countSales() + 1;

    printf("\n=======================================\n");
    printf("            CANTEEN BILL\n");
    printf("=======================================\n");
    printf("Bill No: %d        Date: %s\n", billNo, today);
    printf("---------------------------------------\n");
    printf("%-20s %-5s %-8s %-8s\n", "Item", "Qty", "Price", "Amount");
    printf("---------------------------------------\n");

    for (int i = 0; i < orderCount; i++) {
        int index = findItemById(orderIds[i]);
        float amount = menu[index].price * orderQty[i];
        printf("%-20s %-5d %-8.2f %-8.2f\n",
               menu[index].name, orderQty[i], menu[index].price, amount);
        grandTotal += amount;
        menu[index].stock -= orderQty[i];    // reduce stock
    }

    printf("---------------------------------------\n");
    printf("TOTAL:                        %.2f\n", grandTotal);
    printf("=======================================\n");
    printf("      Thank you! Visit again.\n");

    saveMenu();

    struct Sale s;
    s.billNo = billNo;
    strcpy(s.date, today);
    s.total = grandTotal;
    saveSale(s);
}

// Sales report

void salesReport(void) {
    FILE *fp = fopen(SALES_FILE, "rb");
    struct Sale s;
    char today[15];
    float todayTotal = 0, allTotal = 0;
    int todayBills = 0, allBills = 0;

    if (fp == NULL) {
        printf("\nNo sales recorded yet.\n");
        return;
    }

    getToday(today);

    printf("\n--- Sales Report ---\n");
    printf("%-8s %-12s %-10s\n", "Bill No", "Date", "Total");
    printf("--------------------------------\n");

    while (fread(&s, sizeof(struct Sale), 1, fp) == 1) {
        printf("%-8d %-12s %-10.2f\n", s.billNo, s.date, s.total);
        allTotal += s.total;
        allBills++;
        if (strcmp(s.date, today) == 0) {
            todayTotal += s.total;
            todayBills++;
        }
    }
    fclose(fp);

    printf("--------------------------------\n");
    printf("Today (%s): %d bills, total earning = %.2f\n", today, todayBills, todayTotal);
    printf("All time  : %d bills, total earning = %.2f\n", allBills, allTotal);
}

// Admin login and admin menu 

int adminLogin(void) {
    char password[30];

    for (int attempt = 1; attempt <= 3; attempt++) {
        printf("Enter admin password: ");
        readText(password, sizeof(password));
        if (strcmp(password, ADMIN_PASSWORD) == 0) {
            printf("Login successful!\n");
            return 1;
        }
        printf("Wrong password! (%d/3)\n", attempt);
    }
    return 0;
}

void adminMenu(void) {
    int choice;

    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add item\n");
        printf("2. View menu\n");
        printf("3. Update item\n");
        printf("4. Delete item\n");
        printf("5. Sales report\n");
        printf("0. Logout\n");
        printf("Enter choice: ");
        choice = readInt();

        switch (choice) {
            case 1: addItem(); break;
            case 2: displayMenu(); break;
            case 3: updateItem(); break;
            case 4: deleteItem(); break;
            case 5: salesReport(); break;
            case 0: printf("Logged out.\n"); break;
            default: printf("Invalid choice!\n");
        }
        if (choice != 0) pressEnter();
    } while (choice != 0);
}

// Main

int main(void) {
    int choice;

    loadMenu();

    do {
        printf("\n=====================================\n");
        printf("      CANTEEN MANAGEMENT SYSTEM\n");
        printf("=====================================\n");
        printf("1. View menu\n");
        printf("2. Search item\n");
        printf("3. Place order and get bill\n");
        printf("4. Admin login\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        choice = readInt();

        switch (choice) {
            case 1: displayMenu(); break;
            case 2: searchItem(); break;
            case 3: takeOrder(); break;
            case 4:
                if (adminLogin()) {
                    adminMenu();
                } else {
                    printf("Too many wrong attempts. Access denied.\n");
                }
                break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
        if (choice >= 1 && choice <= 3) pressEnter();
    } while (choice != 0);

    return 0;
}
