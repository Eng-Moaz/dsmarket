#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib>
#include "Product.h"
#include "HashTable.h"
#include "BST.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "PriorityQueue.h"
using namespace std;

struct Action
{
    char type;
    Product item;
};

struct RestockOrder
{
    int id;
    int amount;
};

hashTableType products;
linkedListType<Product> cart;
stackType<Action> undoStack(50);
queueType<string> serviceLine(20);
priorityQueueType checkoutLine(20);
queueType<RestockOrder> restockQueue(20);
double cartTotal = 0;
int arrivalCounter = 0;

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause()
{
    string line;
    cout << "\nPress Enter to continue...";
    if (!getline(cin, line))
        exit(0);
}

int readInt(string message)
{
    string line;
    int value;
    char extra;
    cout << message;
    while (true)
    {
        if (!getline(cin, line))
            exit(0);
        stringstream ss(line);
        if (ss >> value && !(ss >> extra))
            return value;
        cout << "Please enter a number: ";
    }
}

double readDouble(string message)
{
    string line;
    double value;
    char extra;
    cout << message;
    while (true)
    {
        if (!getline(cin, line))
            exit(0);
        stringstream ss(line);
        if (ss >> value && !(ss >> extra))
            return value;
        cout << "Please enter a number: ";
    }
}

string readText(string message)
{
    string value;
    cout << message;
    while (true)
    {
        if (!getline(cin, value))
            exit(0);
        if (value != "")
            return value;
        cout << "Please type something: ";
    }
}

void printHeader()
{
    cout << left << setw(8) << "Code" << setw(15) << "Name" << setw(10) << "Price" << "Qty" << endl;
}

void productsMenu()
{
    int choice;
    do
    {
        clearScreen();
        cout << "--- Products ---" << endl;
        cout << "1. Add product" << endl;
        cout << "2. Search product" << endl;
        cout << "3. Update price and quantity" << endl;
        cout << "4. Delete product" << endl;
        cout << "5. Show all products sorted" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
        {
            Product p;
            p.id = readInt("Code: ");
            p.name = readText("Name: ");
            p.price = readDouble("Price: ");
            p.quantity = readInt("Quantity: ");
            if (products.insert(p))
                cout << "Product added." << endl;
            else
                cout << "This code already exists." << endl;
        }
        else if (choice == 2)
        {
            Product *p = products.search(readInt("Code: "));
            if (p == NULL)
                cout << "Product not found." << endl;
            else
            {
                printHeader();
                cout << *p << endl;
            }
        }
        else if (choice == 3)
        {
            int id = readInt("Code: ");
            double price = readDouble("New price: ");
            int quantity = readInt("New quantity: ");
            if (products.update(id, price, quantity))
                cout << "Product updated." << endl;
            else
                cout << "Product not found." << endl;
        }
        else if (choice == 4)
        {
            if (products.remove(readInt("Code: ")))
                cout << "Product deleted." << endl;
            else
                cout << "Product not found." << endl;
        }
        else if (choice == 5)
        {
            bSearchTreeType<Product> tree;
            products.copyToTree(tree);
            if (tree.isEmpty())
                cout << "No products." << endl;
            else
            {
                printHeader();
                tree.inorderTraversal();
            }
        }
        if (choice != 0)
            pause();
    } while (choice != 0);
}

void cartMenu()
{
    int choice;
    do
    {
        clearScreen();
        cout << "--- Shopping Cart ---" << endl;
        cout << "1. Add item" << endl;
        cout << "2. Remove item" << endl;
        cout << "3. Show cart" << endl;
        cout << "4. Undo last action" << endl;
        cout << "5. Checkout" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
        {
            Product *p = products.search(readInt("Product code: "));
            if (p == NULL)
                cout << "Product not found." << endl;
            else if (p->quantity <= 0)
                cout << "Out of stock." << endl;
            else if (undoStack.isFullStack())
                cout << "Please checkout first." << endl;
            else
            {
                Product item = *p;
                item.quantity = 1;
                cart.insertLast(item);
                p->quantity--;
                cartTotal += item.price;

                Action a;
                a.type = 'A';
                a.item = item;
                undoStack.push(a);
                cout << item.name << " added to the cart." << endl;
            }
        }
        else if (choice == 2)
        {
            Product item;
            item.id = readInt("Product code: ");
            Product *p = products.search(item.id);
            if (p == NULL || !cart.search(item))
                cout << "This item is not in the cart." << endl;
            else if (undoStack.isFullStack())
                cout << "Please checkout first." << endl;
            else
            {
                item = *p;
                item.quantity = 1;
                cart.deleteNode(item);
                p->quantity++;
                cartTotal -= item.price;

                Action a;
                a.type = 'R';
                a.item = item;
                undoStack.push(a);
                cout << item.name << " removed from the cart." << endl;
            }
        }
        else if (choice == 3)
        {
            if (cart.isEmptyList())
                cout << "The cart is empty." << endl;
            else
            {
                printHeader();
                cart.print();
                cout << "Items: " << cart.length() << "   Total: " << cartTotal << endl;
            }
        }
        else if (choice == 4)
        {
            if (undoStack.isEmptyStack())
                cout << "Nothing to undo." << endl;
            else
            {
                Action a = undoStack.top();
                undoStack.pop();
                Product *p = products.search(a.item.id);

                if (a.type == 'A')
                {
                    cart.deleteNode(a.item);
                    cartTotal -= a.item.price;
                    if (p != NULL)
                        p->quantity++;
                    cout << "Undo: " << a.item.name << " taken out of the cart." << endl;
                }
                else
                {
                    cart.insertLast(a.item);
                    cartTotal += a.item.price;
                    if (p != NULL)
                        p->quantity--;
                    cout << "Undo: " << a.item.name << " put back in the cart." << endl;
                }
            }
        }
        else if (choice == 5)
        {
            if (cart.isEmptyList())
                cout << "The cart is empty." << endl;
            else
            {
                cout << "Total to pay: " << cartTotal << endl;
                cout << "Thank you for shopping!" << endl;
                cart.destroyList();
                undoStack.initializeStack();
                cartTotal = 0;
            }
        }
        if (choice != 0)
            pause();
    } while (choice != 0);
}

void serviceMenu()
{
    int choice;
    do
    {
        clearScreen();
        cout << "--- Customer Service Line ---" << endl;
        cout << "1. Add customer to the line" << endl;
        cout << "2. Serve next customer" << endl;
        cout << "3. Show first and last customer" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
        {
            if (serviceLine.isFullQueue())
                cout << "The line is full." << endl;
            else
            {
                serviceLine.addQueue(readText("Customer name: "));
                cout << "Customer added." << endl;
            }
        }
        else if (choice == 2)
        {
            if (serviceLine.isEmptyQueue())
                cout << "The line is empty." << endl;
            else
            {
                cout << "Serving " << serviceLine.front() << endl;
                serviceLine.deleteQueue();
            }
        }
        else if (choice == 3)
        {
            if (serviceLine.isEmptyQueue())
                cout << "The line is empty." << endl;
            else
            {
                cout << "First: " << serviceLine.front() << endl;
                cout << "Last: " << serviceLine.back() << endl;
            }
        }
        if (choice != 0)
            pause();
    } while (choice != 0);
}

void checkoutMenu()
{
    int choice;
    do
    {
        clearScreen();
        cout << "--- Express / VIP Checkout ---" << endl;
        cout << "1. Add customer" << endl;
        cout << "2. Serve next customer" << endl;
        cout << "3. Show next customer" << endl;
        cout << "4. Change customer priority" << endl;
        cout << "5. Show waiting customers" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
        {
            if (checkoutLine.isFull())
                cout << "The line is full." << endl;
            else
            {
                Customer c;
                c.name = readText("Customer name: ");
                c.priority = readInt("Priority (1 normal, 2 express, 3 VIP): ");
                arrivalCounter++;
                c.arrival = arrivalCounter;
                checkoutLine.insert(c);
                cout << "Customer added." << endl;
            }
        }
        else if (choice == 2)
        {
            if (checkoutLine.isEmpty())
                cout << "The line is empty." << endl;
            else
            {
                cout << "Serving " << checkoutLine.front().name << endl;
                checkoutLine.deleteTop();
            }
        }
        else if (choice == 3)
        {
            if (checkoutLine.isEmpty())
                cout << "The line is empty." << endl;
            else
                cout << "Next: " << checkoutLine.front().name << endl;
        }
        else if (choice == 4)
        {
            string name = readText("Customer name: ");
            int priority = readInt("New priority: ");
            if (checkoutLine.updatePriority(name, priority))
                cout << "Priority updated." << endl;
            else
                cout << "Customer not found." << endl;
        }
        else if (choice == 5)
        {
            if (checkoutLine.isEmpty())
                cout << "The line is empty." << endl;
            else
                checkoutLine.print();
        }
        if (choice != 0)
            pause();
    } while (choice != 0);
}

void restockMenu()
{
    int choice;
    do
    {
        clearScreen();
        cout << "--- Restocking ---" << endl;
        cout << "1. Request restock" << endl;
        cout << "2. Receive next order" << endl;
        cout << "3. Check status" << endl;
        cout << "0. Back" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
        {
            RestockOrder order;
            order.id = readInt("Product code: ");
            order.amount = readInt("Amount: ");
            if (products.search(order.id) == NULL)
                cout << "Product not found." << endl;
            else if (order.amount <= 0)
                cout << "Amount must be more than zero." << endl;
            else if (restockQueue.isFullQueue())
                cout << "Too many pending orders." << endl;
            else
            {
                restockQueue.addQueue(order);
                cout << "Order added." << endl;
            }
        }
        else if (choice == 2)
        {
            if (restockQueue.isEmptyQueue())
                cout << "No pending orders." << endl;
            else
            {
                RestockOrder order = restockQueue.front();
                restockQueue.deleteQueue();
                Product *p = products.search(order.id);
                if (p == NULL)
                    cout << "Product no longer exists." << endl;
                else
                {
                    p->quantity += order.amount;
                    cout << p->name << " now has " << p->quantity << " in stock." << endl;
                }
            }
        }
        else if (choice == 3)
        {
            if (restockQueue.isEmptyQueue())
                cout << "No pending orders." << endl;
            else
                cout << "Next order: product " << restockQueue.front().id
                     << ", amount " << restockQueue.front().amount << endl;
        }
        if (choice != 0)
            pause();
    } while (choice != 0);
}

void loadProducts()
{
    Product list[] = {
        {101, "Milk", 25.50, 40},
        {205, "Bread", 10.00, 60},
        {150, "Eggs", 65.00, 25},
        {330, "Rice", 42.75, 30},
        {120, "Cheese", 90.00, 4},
        {410, "Apples", 35.00, 50},
        {275, "Juice", 30.25, 3},
        {180, "Chicken", 160.00, 15}
    };

    for (int i = 0; i < 8; i++)
        products.insert(list[i]);
}

int main()
{
    cout << fixed << setprecision(2);
    loadProducts();

    int choice;
    do
    {
        clearScreen();
        cout << "===== Supermarket Management System =====" << endl;
        cout << "1. Products" << endl;
        cout << "2. Shopping cart" << endl;
        cout << "3. Customer service line" << endl;
        cout << "4. Express / VIP checkout" << endl;
        cout << "5. Restocking" << endl;
        cout << "0. Exit" << endl;
        choice = readInt("Choice: ");

        if (choice == 1)
            productsMenu();
        else if (choice == 2)
            cartMenu();
        else if (choice == 3)
            serviceMenu();
        else if (choice == 4)
            checkoutMenu();
        else if (choice == 5)
            restockMenu();
    } while (choice != 0);

    return 0;
}
