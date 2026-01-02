#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;


class Product {
public:
    int id;
    char name[50];
    float price;

    Product() {}

    Product(int i, const char* n, float p) {
        id = i;
        strcpy(name, n);
        price = p;
    }
};


class CartItem {
public:
    Product product;
    int quantity;

    CartItem() {}

    CartItem(Product p, int q) {
        product = p;
        quantity = q;
    }
};


class ShoppingCart {
private:
    static const int MAX_ITEMS = 100;
    CartItem cart[MAX_ITEMS];
    int cartSize;

public:
    ShoppingCart() {
        cartSize = 0;
    }

    void addItem(Product p, int quantity) {
        if (cartSize < MAX_ITEMS) {
            cart[cartSize++] = CartItem(p, quantity);
            cout << "Added: " << p.name << " x " << quantity << endl;
        } else {
            cout << "Cart is full!\n";
        }
    }

    void viewBill() {
        if (cartSize == 0) {
            cout << "Cart is empty.\n";
            return;
        }

        float total = 0;
        cout << "\n------ BILL ------\n";
        cout << "ID\tName\t\tPrice\tQty\tTotal\n";

        for (int i = 0; i < cartSize; i++) {
            float itemTotal = cart[i].product.price * cart[i].quantity;
            total += itemTotal;
            cout << cart[i].product.id << "\t" << cart[i].product.name
                 << "\t₹" << cart[i].product.price << "\t" << cart[i].quantity
                 << "\t₹" << itemTotal << endl;
        }

        float discount = 0;
        if (total >= 5000) discount = total * 0.2f;
        else if (total >= 2000) discount = total * 0.1f;

        cout << "\nSubtotal: ₹" << total;
        cout << "\nDiscount: ₹" << discount;
        cout << "\nFinal Amount: ₹" << (total - discount) << "\n";
    }

    void saveToFile(const char* filename) {
        ofstream file(filename);
        if (!file) {
            cout << "Error writing to file.\n";
            return;
        }

        float total = 0;
        file << "------ ORDER DETAILS ------\n";
        file << "ID\tName\t\tPrice\tQty\tTotal\n";

        for (int i = 0; i < cartSize; i++) {
            float itemTotal = cart[i].product.price * cart[i].quantity;
            total += itemTotal;
            file << cart[i].product.id << "\t" << cart[i].product.name
                 << "\t₹" << cart[i].product.price << "\t" << cart[i].quantity
                 << "\t₹" << itemTotal << endl;
        }

        float discount = 0;
        if (total >= 5000) discount = total * 0.2f;
        else if (total >= 2000) discount = total * 0.1f;

        file << "\nSubtotal: ₹" << total;
        file << "\nDiscount: ₹" << discount;
        file << "\nFinal Amount: ₹" << (total - discount) << "\n";

        file.close();
        cout << "Order saved to " << filename << "\n";
    }

    void clearCart() {
        cartSize = 0;
        cout << "Cart cleared.\n";
    }
};


int main() {
    Product products[5] = {
        Product(1, "Laptop", 55000),
        Product(2, "Mouse", 500),
        Product(3, "Keyboard", 1200),
        Product(4, "Monitor", 8000),
        Product(5, "USB Cable", 250)
    };

    ShoppingCart cart;
    int choice;

    do {
        cout << "\n----- Shopping Cart Menu -----\n";
        cout << "1. Show Products\n";
        cout << "2. Add to Cart (Multiple)\n";
        cout << "3. View Bill\n";
        cout << "4. Clear Cart\n";
        cout << "5. Save and Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                for (int i = 0; i < 5; i++) {
                    cout << products[i].id << ". " << products[i].name << " - ₹" << products[i].price << endl;
                }
                break;

            case 2: {
                int count;
                cout << "How many products to add? ";
                cin >> count;
                for (int c = 0; c < count; c++) {
                    int pid, qty;
                    cout << "\nProduct #" << (c + 1) << endl;
                    cout << "Enter Product ID: ";
                    cin >> pid;
                    cout << "Enter Quantity: ";
                    cin >> qty;

                    bool found = false;
                    for (int i = 0; i < 5; i++) {
                        if (products[i].id == pid) {
                            cart.addItem(products[i], qty);
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Invalid product ID! Try again.\n";
                        c--;
                    }
                }
                break;
            }

            case 3:
                cart.viewBill();
                break;

            case 4:
                cart.clearCart();
                break;

            case 5:
                cart.saveToFile("order.txt");
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}
