#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_PRODUCTS = 100;

int codes[MAX_PRODUCTS], qtys[MAX_PRODUCTS];
float prices[MAX_PRODUCTS], discounts[MAX_PRODUCTS];
string names[MAX_PRODUCTS];
int productCount = 0;

void loadProducts() {
    ifstream file("database.txt");
    productCount = 0;
    while (file >> codes[productCount] >> names[productCount] >> prices[productCount] >> discounts[productCount])
        productCount++;
    file.close();
}

void saveProducts() {
    ofstream file("database.txt");
    for (int i = 0; i < productCount; i++)
        file << codes[i] << " " << names[i] << " " << prices[i] << " " << discounts[i] << "\n";
    file.close();
}

void listProducts() {
    cout << "\nCode\tName\tPrice\tDiscount\n";
    for (int i = 0; i < productCount; i++)
        cout << codes[i] << "\t" << names[i] << "\t" << prices[i] << "\t" << discounts[i] << "%\n";
}

void addProduct() {
    int code;
    string name;
    float price, discount;

    cout << "Enter Product Code: "; cin >> code;

    for (int i = 0; i < productCount; i++) {
        if (codes[i] == code) {
            cout << "Product already exists!\n";
            return;
        }
    }

    cout << "Enter Name: "; cin >> name;
    cout << "Enter Price: "; cin >> price;
    cout << "Enter Discount: "; cin >> discount;

    codes[productCount] = code;
    names[productCount] = name;
    prices[productCount] = price;
    discounts[productCount] = discount;
    productCount++;

    saveProducts();
    cout << "Product added.\n";
}

void editProduct() {
    int code;
    cout << "Enter Product Code to Edit: "; cin >> code;

    for (int i = 0; i < productCount; i++) {
        if (codes[i] == code) {
            cout << "Enter New Name: "; cin >> names[i];
            cout << "Enter New Price: "; cin >> prices[i];
            cout << "Enter New Discount: "; cin >> discounts[i];
            saveProducts();
            cout << "Product updated.\n";
            return;
        }
    }
    cout << "Product not found.\n";
}

void deleteProduct() {
    int code;
    cout << "Enter Product Code to Delete: "; cin >> code;

    for (int i = 0; i < productCount; i++) {
        if (codes[i] == code) {
            for (int j = i; j < productCount - 1; j++) {
                codes[j] = codes[j + 1];
                names[j] = names[j + 1];
                prices[j] = prices[j + 1];
                discounts[j] = discounts[j + 1];
            }
            productCount--;
            saveProducts();
            cout << "Product deleted.\n";
            return;
        }
    }
    cout << "Product not found.\n";
}

void generateReceipt() {
    int orderCodes[MAX_PRODUCTS], orderQtys[MAX_PRODUCTS], orderCount = 0;
    char more;
    float total = 0;

    listProducts();

    do {
        cout << "Enter Product Code: ";
        cin >> orderCodes[orderCount];
        cout << "Enter Quantity: ";
        cin >> orderQtys[orderCount];
        orderCount++;

        cout << "Add more? (y/n): ";
        cin >> more;
    } while (more == 'y');

    cout << "\nRECEIPT\nCode\tName\tQty\tPrice\tAmount\tNet\n";
    for (int i = 0; i < orderCount; i++) {
        for (int j = 0; j < productCount; j++) {
            if (codes[j] == orderCodes[i]) {
                float amount = prices[j] * orderQtys[i];
                float net = amount - (amount * discounts[j] / 100);
                total += net;

                cout << codes[j] << "\t" << names[j] << "\t" << orderQtys[i] << "\t"
                     << prices[j] << "\t" << amount << "\t" << net << "\n";
                break;
            }
        }
    }
    cout << "Total: " << total << "\n";
}

void adminMenu() {
    int choice;
    do {
        cout << "\nAdmin Menu:\n1. Add Product\n2. Edit Product\n3. Delete Product\n4. Back\nChoose: ";
        cin >> choice;
        switch (choice) {
            case 1: addProduct(); break;
            case 2: editProduct(); break;
            case 3: deleteProduct(); break;
            case 4: return;
            default: cout << "Invalid option.\n";
        }
    } while (true);
}

void mainMenu() {
    int choice;
    string email, password;
    loadProducts();

    while (true) {
        cout << "\nMain Menu:\n1. Admin\n2. Buyer\n3. Exit\nChoose: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Email: "; cin >> email;
                cout << "Password: "; cin >> password;
                if (email == "admin@gmail.com" && password == "admin123")
                    adminMenu();
                else
                    cout << "Invalid credentials!\n";
                break;
            case 2:
                generateReceipt();
                break;
            case 3:
                return;
            default:
                cout << "Invalid option.\n";
        }
    }
}

int main() {
    mainMenu();
    return 0;
}

