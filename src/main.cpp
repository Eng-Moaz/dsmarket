#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include "HashTable.h"
#include "BST.h"
#include "Queue.h"
#include "PriorityQueue.h"
#include "LinkedList.h"
#include "Stack.h"
using namespace std;

struct RestockOrder {
    int id;
    int amount;
};

HashTable products;
LinkedList cart;
Stack undoStack;
PriorityQueue checkoutLine;
Queue<string> serviceDesk;
Queue<RestockOrder> restockQueue;

int nextCustomerId = 1;
int arrivalCounter = 0;
double totalSales = 0;
int itemsSold = 0;
int customersServed = 0;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int readInt(string prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

double readDouble(string prompt) {
    double value;
    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof())
            exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string readText(string prompt) {
    string text;
    while (text.empty()) {
        cout << prompt;
        if (!getline(cin, text))
            exit(0);
    }
    return text;
}

void pause() {
    cout << "\nPress Enter to continue...";
    string line;
    if (!getline(cin, line))
        exit(0);
}

void title(string text) {
    clearScreen();
    cout << "========================================\n";
    cout << "  " << text << "\n";
    cout << "========================================\n";
}

string priorityName(int priority) {
    if (priority == 3)
        return "VIP";
    if (priority == 2)
        return "Express";
    return "Regular";
}

void printProducts(vector<Product> list) {
    cout << left << setw(8) << "Code" << setw(18) << "Name" << setw(10) << "Price" << "Stock\n";
    for (int i = 0; i < (int)list.size(); i++) {
        cout << left << setw(8) << list[i].id << setw(18) << list[i].name
             << setw(10) << fixed << setprecision(2) << list[i].price << list[i].quantity << "\n";
    }
}

void printProduct(Product* p) {
    if (p == nullptr) {
        cout << "Product not found.\n";
        return;
    }
    cout << "Code: " << p->id << "\nName: " << p->name
         << "\nPrice: " << fixed << setprecision(2) << p->price
         << "\nStock: " << p->quantity << "\n";
}

void printCart() {
    vector<CartItem> items = cart.getAll();
    if (items.empty()) {
        cout << "Cart is empty.\n";
        return;
    }
    for (int i = 0; i < (int)items.size(); i++) {
        cout << left << setw(18) << items[i].name << " x" << setw(5) << items[i].quantity
             << fixed << setprecision(2) << items[i].price * items[i].quantity << "\n";
    }
    cout << "TOTAL: " << cart.total() << "\n";
}

vector<Product> sortedProducts(BST& tree) {
    vector<Product> all = products.getAll();
    for (int i = 0; i < (int)all.size(); i++)
        tree.insert(all[i]);
    return tree.inorder();
}

void scanItem() {
    Product* p = products.search(readInt("Product code: "));
    if (p == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    int quantity = readInt("Quantity: ");
    int inCart = 0;
    CartItem* existing = cart.find(p->id);
    if (existing != nullptr)
        inCart = existing->quantity;

    if (quantity <= 0 || inCart + quantity > p->quantity) {
        cout << "Not enough stock.\n";
        return;
    }

    CartItem item = {p->id, p->name, p->price, quantity};
    cart.add(item);
    undoStack.push({"add", item});
    cout << "Added " << quantity << " x " << p->name << ".\n";
}

void removeItem() {
    CartItem* found = cart.find(readInt("Product code: "));
    if (found == nullptr) {
        cout << "Item is not in the cart.\n";
        return;
    }

    CartItem item = *found;
    cart.remove(item.id, item.quantity);
    undoStack.push({"remove", item});
    cout << "Removed " << item.name << ".\n";
}

void undoLast() {
    if (undoStack.isEmpty()) {
        cout << "Nothing to undo.\n";
        return;
    }

    Operation op = undoStack.pop();
    if (op.action == "add")
        cart.remove(op.item.id, op.item.quantity);
    else
        cart.add(op.item);
    cout << "Undone.\n";
}

bool pay() {
    double total = cart.total();
    if (total == 0) {
        cout << "Cart is empty.\n";
        return false;
    }

    double paid = readDouble("Amount paid: ");
    if (paid < total) {
        cout << "Not enough money.\n";
        return false;
    }

    vector<CartItem> items = cart.getAll();
    for (int i = 0; i < (int)items.size(); i++) {
        Product* p = products.search(items[i].id);
        if (p != nullptr)
            p->quantity -= items[i].quantity;
        itemsSold += items[i].quantity;
    }
    totalSales += total;

    cout << "Change: " << fixed << setprecision(2) << paid - total << "\n";
    cout << "Thank you!\n";
    cart.clear();
    undoStack.clear();
    return true;
}

void saleScreen(Customer customer) {
    while (true) {
        title("Sale - " + customer.name + " (" + priorityName(customer.priority) + ")");
        printCart();
        cout << "\n1. Scan item\n2. Remove item\n3. Undo\n4. Pay\n5. Cancel sale\n";
        int choice = readInt("Choose: ");

        if ((choice == 1 || choice == 2) && undoStack.isFull()) {
            cout << "Too many actions, please pay or cancel.\n";
        } else if (choice == 1) {
            scanItem();
        } else if (choice == 2) {
            removeItem();
        } else if (choice == 3) {
            undoLast();
        } else if (choice == 4) {
            if (pay()) {
                pause();
                return;
            }
        } else if (choice == 5) {
            cart.clear();
            undoStack.clear();
            cout << "Sale cancelled.\n";
            pause();
            return;
        }
        pause();
    }
}

void cashierMenu() {
    while (true) {
        title("Cashier");
        if (checkoutLine.isEmpty())
            cout << "No customers waiting.\n";
        else
            cout << "Next: " << checkoutLine.peek().name << "\n";

        cout << "\n1. Customer joins the line\n2. Serve next customer\n3. Show waiting customers\n4. Change customer priority\n0. Back\n";
        int choice = readInt("Choose: ");

        if (choice == 0)
            return;

        if (choice == 1) {
            if (checkoutLine.isFull()) {
                cout << "The line is full.\n";
            } else {
                string name = readText("Name: ");
                string vip = readText("VIP member? (y/n): ");
                int basket = readInt("Items in basket: ");

                int priority = 1;
                if (vip == "y" || vip == "Y")
                    priority = 3;
                else if (basket <= 10)
                    priority = 2;

                checkoutLine.insert({nextCustomerId, name, priority, arrivalCounter});
                cout << name << " joined as " << priorityName(priority) << " (number " << nextCustomerId << ").\n";
                nextCustomerId++;
                arrivalCounter++;
            }
        } else if (choice == 2) {
            if (checkoutLine.isEmpty()) {
                cout << "No customers waiting.\n";
            } else {
                customersServed++;
                saleScreen(checkoutLine.extractTop());
                continue;
            }
        } else if (choice == 3) {
            vector<Customer> list = checkoutLine.getAll();
            for (int i = 0; i < (int)list.size(); i++)
                cout << "Number " << list[i].id << ": " << list[i].name << " (" << priorityName(list[i].priority) << ")\n";
        } else if (choice == 4) {
            int id = readInt("Customer number: ");
            int priority = readInt("New priority (1 Regular, 2 Express, 3 VIP): ");
            if (priority < 1 || priority > 3)
                cout << "Invalid priority.\n";
            else if (checkoutLine.updatePriority(id, priority))
                cout << "Priority changed.\n";
            else
                cout << "Customer not found.\n";
        }
        pause();
    }
}

void inventoryMenu() {
    while (true) {
        title("Inventory");
        cout << "1. Show all products\n2. Find by code\n3. Find by name\n4. Add product\n5. Update product\n6. Remove product\n0. Back\n";
        int choice = readInt("Choose: ");

        if (choice == 0)
            return;

        if (choice == 1) {
            BST tree;
            printProducts(sortedProducts(tree));
        } else if (choice == 2) {
            printProduct(products.search(readInt("Code: ")));
        } else if (choice == 3) {
            BST tree;
            sortedProducts(tree);
            printProduct(tree.search(readText("Name: ")));
        } else if (choice == 4) {
            int id = readInt("Code: ");
            string name = readText("Name: ");
            double price = readDouble("Price: ");
            int quantity = readInt("Stock: ");
            if (id <= 0 || price < 0 || quantity < 0)
                cout << "Invalid product data.\n";
            else if (products.insert({id, name, price, quantity}))
                cout << "Product added.\n";
            else
                cout << "This code is already used.\n";
        } else if (choice == 5) {
            Product* p = products.search(readInt("Code: "));
            if (p == nullptr) {
                cout << "Product not found.\n";
            } else {
                printProduct(p);
                double price = readDouble("New price: ");
                int quantity = readInt("New stock: ");
                products.update(p->id, price, quantity);
                cout << "Product updated.\n";
            }
        } else if (choice == 6) {
            if (products.remove(readInt("Code: ")))
                cout << "Product removed.\n";
            else
                cout << "Product not found.\n";
        }
        pause();
    }
}

void restockMenu() {
    while (true) {
        title("Restocking");
        cout << "Pending orders: " << restockQueue.size() << "\n";
        cout << "\n1. Order stock\n2. Receive next delivery\n3. Show pending orders\n0. Back\n";
        int choice = readInt("Choose: ");

        if (choice == 0)
            return;

        if (choice == 1) {
            if (restockQueue.isFull()) {
                cout << "Too many pending orders.\n";
            } else {
                Product* p = products.search(readInt("Product code: "));
                if (p == nullptr) {
                    cout << "Product not found.\n";
                } else {
                    int amount = readInt("Amount: ");
                    if (amount <= 0) {
                        cout << "Invalid amount.\n";
                    } else {
                        restockQueue.enqueue({p->id, amount});
                        cout << "Order placed.\n";
                    }
                }
            }
        } else if (choice == 2) {
            if (restockQueue.isEmpty()) {
                cout << "No pending orders.\n";
            } else {
                RestockOrder order = restockQueue.dequeue();
                Product* p = products.search(order.id);
                if (p == nullptr) {
                    cout << "Product no longer exists.\n";
                } else {
                    p->quantity += order.amount;
                    cout << "Received " << order.amount << " x " << p->name << ". Stock: " << p->quantity << "\n";
                }
            }
        } else if (choice == 3) {
            vector<RestockOrder> list = restockQueue.getAll();
            for (int i = 0; i < (int)list.size(); i++)
                cout << i + 1 << ". Code " << list[i].id << " x " << list[i].amount << "\n";
        }
        pause();
    }
}

void serviceDeskMenu() {
    while (true) {
        title("Customer Service");
        if (serviceDesk.isEmpty())
            cout << "Nobody is waiting.\n";
        else
            cout << "Waiting: " << serviceDesk.size() << "  First: " << serviceDesk.front()
                 << "  Last: " << serviceDesk.back() << "\n";

        cout << "\n1. New customer\n2. Serve next customer\n0. Back\n";
        int choice = readInt("Choose: ");

        if (choice == 0)
            return;

        if (choice == 1) {
            if (serviceDesk.isFull()) {
                cout << "The line is full.\n";
            } else {
                serviceDesk.enqueue(readText("Name: "));
                cout << "Customer added to the line.\n";
            }
        } else if (choice == 2) {
            if (serviceDesk.isEmpty()) {
                cout << "Nobody is waiting.\n";
            } else {
                cout << "Serving " << serviceDesk.dequeue() << ".\n";
                customersServed++;
            }
        }
        pause();
    }
}

void report() {
    title("Daily Report");
    cout << "Total sales: " << fixed << setprecision(2) << totalSales << "\n";
    cout << "Items sold: " << itemsSold << "\n";
    cout << "Customers served: " << customersServed << "\n";
    cout << "\nLow stock (5 or less):\n";

    vector<Product> all = products.getAll();
    for (int i = 0; i < (int)all.size(); i++) {
        if (all[i].quantity <= 5)
            cout << "  " << all[i].name << " (" << all[i].quantity << " left)\n";
    }
    pause();
}

void loadProducts() {
    products.insert({101, "Milk", 25.50, 40});
    products.insert({205, "Bread", 10.00, 60});
    products.insert({150, "Eggs", 65.00, 25});
    products.insert({330, "Rice", 42.75, 30});
    products.insert({120, "Cheese", 90.00, 4});
    products.insert({410, "Apples", 35.00, 50});
    products.insert({275, "Juice", 30.25, 3});
    products.insert({180, "Chicken", 160.00, 15});
}

int main() {
    loadProducts();

    while (true) {
        title("SUPERMARKET MANAGEMENT SYSTEM");
        cout << "1. Cashier\n2. Inventory\n3. Restocking\n4. Customer service\n5. Daily report\n0. Exit\n";
        int choice = readInt("Choose: ");

        if (choice == 0)
            break;
        if (choice == 1)
            cashierMenu();
        else if (choice == 2)
            inventoryMenu();
        else if (choice == 3)
            restockMenu();
        else if (choice == 4)
            serviceDeskMenu();
        else if (choice == 5)
            report();
    }

    return 0;
}
