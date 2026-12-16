#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

// ---------------------- VALIDATION FUNCTIONS ---------------------
bool isValidName(const string &name) {
    for (char c : name) if (!isalpha(c) && c != ' ') return false;
    return !name.empty();
}

bool isValidPhone(const string &phone) {
    if (phone.length() < 10 || phone.length() > 13) return false;
    for (char c : phone) if (!isdigit(c)) return false;
    return true;
}

// ---------------------- MENU ITEM CLASS --------------------------
class MenuItem {
public:
    int id;
    string name;
    int price;
    MenuItem* next;

    MenuItem(int _id, string _name, int _price) : id(_id), name(_name), price(_price), next(nullptr) {}
};

// ---------------------- MENU CLASS -------------------------------
class Menu {
public:
    string category;
    MenuItem* head;

    Menu(string cat) : category(cat), head(nullptr) {}

    void addItem(int id, string name, int price) {
        MenuItem* item = new MenuItem(id, name, price);
        if (!head) head = item;
        else {
            MenuItem* t = head;
            while (t->next) t = t->next;
            t->next = item;
        }
    }

    MenuItem* findById(int id) {
        MenuItem* t = head;
        while (t) {
            if (t->id == id) return t;
            t = t->next;
        }
        return nullptr;
    }

    void showAll() {
        cout << "\n===== " << category << " =====\n";
        cout << "ID\tItem Name\tPrice\n";
        cout << "---------------------------\n";
        MenuItem* t = head;
        while (t) {
            cout << t->id << "\t" << t->name << "\t" << t->price << "\n";
            t = t->next;
        }
        cout << "---------------------------\n";
    }
};

// ---------------------- CART ITEM CLASS --------------------------
class CartItem {
public:
    int id;
    string name;
    int price;
    int quantity;
    CartItem* next;

    CartItem(int _id, string _name, int _price, int _qty)
        : id(_id), name(_name), price(_price), quantity(_qty), next(nullptr) {}
};

// ---------------------- CART CLASS -------------------------------
class Cart {
public:
    CartItem* head;
    Cart() : head(nullptr) {}

    void addItem(int id, string name, int price, int qty) {
        CartItem* t = head;
        while (t) {
            if (t->id == id) {
                t->quantity += qty;
                cout << qty << " x " << name << " added to cart\n";
                return;
            }
            t = t->next;
        }
        CartItem* item = new CartItem(id, name, price, qty);
        item->next = head;
        head = item;
        cout << qty << " x " << name << " added to cart\n";
    }

    void showCart() {
        if (!head) {
            cout << "Cart is empty!\n";
            return;
        }
        cout << "\n===== YOUR CART =====\n";
        cout << "ID\tItem\tQty\tPrice\tTotal\n";
        cout << "----------------------------\n";
        CartItem* t = head;
        int total = 0;
        while (t) {
            int totalItem = t->price * t->quantity;
            cout << t->id << "\t" << t->name << "\t" << t->quantity << "\t" << t->price << "\t" << totalItem << "\n";
            total += totalItem;
            t = t->next;
        }
        cout << "----------------------------\n";
        cout << "Subtotal: Rs " << total << "\n";
    }

    double checkout(string name, string phone) {
        if (!head) {
            cout << "Cart is empty!\n";
            return 0;
        }
        double total = 0;
        CartItem* t = head;
        cout << "\n===== BILL =====\n";
        cout << "Customer: " << name << "\n";
        cout << "Phone: " << phone << "\n";
        cout << "ID\tItem\tQty\tPrice\tTotal\n";
        cout << "-------------------------------\n";
        while (t) {
            int totalItem = t->price * t->quantity;
            cout << t->id << "\t" << t->name << "\t" << t->quantity << "\t" << t->price << "\t" << totalItem << "\n";
            total += totalItem;
            CartItem* tmp = t;
            t = t->next;
            delete tmp;
        }
        head = nullptr;
        double gst = total * 0.17;
        double finalAmount = total + gst;
        cout << "-------------------------------\n";
        cout << "Subtotal: Rs " << total << "\n";
        cout << "GST 17%: Rs " << gst << "\n";
        cout << "Grand Total: Rs " << finalAmount << "\n";
        cout << "===============================\n";
        cout << "THANK YOU FOR ORDERING!\n";
        return finalAmount;
    }
};

// ---------------------- MAIN FUNCTION --------------------------
int main() {
    Menu fastFood("Fast Food Menu");
    Menu chinese("Chinese Menu");

    // Fast Food Menu
    fastFood.addItem(101, "Zinger Burger", 350);
    fastFood.addItem(102, "Chicken Burger", 300);
    fastFood.addItem(103, "Fries", 120);
    fastFood.addItem(104, "Pizza Slice", 200);

    // Chinese Menu
    chinese.addItem(201, "Noodles", 300);
    chinese.addItem(202, "Manchurian", 350);
    chinese.addItem(203, "Fried Rice", 280);
    chinese.addItem(204, "Spring Roll", 200);

    Cart cart;
    string name, phone;

    cout << "======= WELCOME TO CHEEZIOUS =======\n";

    // Get user details
    do {
        cout << "Enter your Name: ";
        getline(cin, name);
        if (!isValidName(name)) cout << "Invalid! Use letters only.\n";
    } while (!isValidName(name));

    do {
        cout << "Enter Phone Number: ";
        getline(cin, phone);
        if (!isValidPhone(phone)) cout << "Invalid! Use digits only.\n";
    } while (!isValidPhone(phone));

    int choice;
    do {
        system("cls");
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Fast Food Menu\n";
        cout << "2. Chinese Menu\n";
        cout << "3. View Cart\n";
        cout << "4. Checkout & Bill\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        system("cls");
        if (choice == 1) {
            fastFood.showAll();
            int id, qty;
            cout << "Enter Item ID to add (0 to skip): ";
            cin >> id;
            if (id != 0) {
                cout << "Enter quantity: ";
                cin >> qty;
                MenuItem* item = fastFood.findById(id);
                if (item) cart.addItem(item->id, item->name, item->price, qty);
                else cout << "Invalid ID!\n";
            }
        } else if (choice == 2) {
            chinese.showAll();
            int id, qty;
            cout << "Enter Item ID to add (0 to skip): ";
            cin >> id;
            if (id != 0) {
                cout << "Enter quantity: ";
                cin >> qty;
                MenuItem* item = chinese.findById(id);
                if (item) cart.addItem(item->id, item->name, item->price, qty);
                else cout << "Invalid ID!\n";
            }
        } else if (choice == 3) {
            cart.showCart();
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        } else if (choice == 4) {
            cart.checkout(name, phone);
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        } else if (choice == 0) {
            cout << "Exiting...\n";
        } else {
            cout << "Invalid option!\n";
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }

    } while (choice != 0);

    return 0;
}