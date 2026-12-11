# KJB Restaurant POS

## 📌 Brief Description
**KJB Restaurant POS** is a console-based Point of Sale (POS) and management system written in C. Designed for restaurant operations, it provides a dual-interface system: a Cashier module for taking customer orders and generating receipts, and an Admin/Owner module for managing the menu, inventory, and viewing sales reports. 

### **Key Features:**
*   **Cashier & Admin Login:** Separate authentication for cashiers and administrators.
*   **Order Management:** Menu for Dishes, Side Dishes, and Drinks (Soft Drinks, Beer, Juice).
*   **Real-time Stock Checking:** Prevents ordering out-of-stock drinks and automatically updates inventory upon purchase.
*   **Automated Receipts:** Calculates totals, computes change, and saves purchase records to a text file.
*   **Admin Dashboard:** Add or delete products, modify prices, and manage user accounts.
*   **Sales Tracking:** Calculates total earnings by reading the purchase history file.
*   **Audit Logs:** Records the date and time whenever a product is added or deleted.

---

## 🛠️ Tech Stack
*   **Language:** C
*   **Environment:** Windows Console (uses `<windows.h>` and `<conio.h>`)
*   **Data Storage:** Local Text Files (`.txt`)

---

## 🚀 How to Set Up the Project

Follow these steps to compile and run the application locally on your machine.

### **1. Prerequisites**
*   A C compiler (like **GCC** via MinGW, or an IDE like **Dev-C++**, **Code::Blocks**, or **Visual Studio**).
*   *Note: This program uses Windows-specific libraries (`windows.h`), so it must be run on a Windows machine.*

### **2. File Preparation**
Ensure all `.txt` files (e.g., `dish.txt`, `softdrinks.txt`, `accountUsers.txt`) are in the **same directory** as your compiled executable. If starting fresh, you can create blank text files with those names, and the program will populate them as you add items.

### **3. Compile the Code (Command Line)**
If you are using a terminal/command prompt with GCC, navigate to the project folder and compile the source code:

```bash
gcc "KBJ Programming.c" -o "KBJ Programming.exe"
```

### **4. Run the Application**
Run the generated executable:
```bash
"KBJ Programming.exe"
```
*(Or simply double-click the `.exe` file in your file explorer).*

### **5. Default Credentials**
*   **Admin Login:**
    *   Username: `user`
    *   Password: `123`
*   **Cashier Login:** You must first log in as an Admin, go to **Add Account**, and register a cashier account before you can log in through the Cashier Menu.

---

## 📂 Project Structure Overview
*   `KBJ Programming.c` - The main C source code containing all logic and UI.
*   `accountUsers.txt` - Stores cashier login credentials.
*   `dish.txt`, `sidedish.txt`, `softdrinks.txt`, `beers.txt`, `juices.txt` - Store product names, prices, and stock quantities.
*   `purcahse_order_record.txt` - Stores completed customer orders (used for calculating total sales). *(Note: Filename has a typo as per source code)*.
*   `*_add_record.txt` & `*_delete_record.txt` - Logs timestamps for inventory changes.

***
