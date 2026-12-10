#pragma once
#include <string>
#include <vector>
using namespace std;

struct CartItem {
    int id;
    string name;
    double price;
    int quantity;
};

class LinkedList {
private:
    struct Node {
        CartItem data;
        Node* next;
    };

    Node* head;

public:
    LinkedList() {
        head = nullptr;
    }

    ~LinkedList() {
        clear();
    }

    bool isEmpty() {
        return head == nullptr;
    }

    CartItem* find(int id) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.id == id)
                return &current->data;
            current = current->next;
        }
        return nullptr;
    }

    void add(CartItem item) {
        CartItem* existing = find(item.id);
        if (existing != nullptr) {
            existing->quantity += item.quantity;
            return;
        }

        Node* newNode = new Node;
        newNode->data = item;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = newNode;
    }

    void remove(int id, int amount) {
        Node* current = head;
        Node* prev = nullptr;

        while (current != nullptr) {
            if (current->data.id == id) {
                current->data.quantity -= amount;
                if (current->data.quantity <= 0) {
                    if (prev == nullptr)
                        head = current->next;
                    else
                        prev->next = current->next;
                    delete current;
                }
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    vector<CartItem> getAll() {
        vector<CartItem> result;
        Node* current = head;
        while (current != nullptr) {
            result.push_back(current->data);
            current = current->next;
        }
        return result;
    }

    double total() {
        double sum = 0;
        Node* current = head;
        while (current != nullptr) {
            sum += current->data.price * current->data.quantity;
            current = current->next;
        }
        return sum;
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};
