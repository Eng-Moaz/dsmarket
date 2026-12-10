#pragma once
#include <string>
#include "LinkedList.h"
using namespace std;

struct Operation {
    string action;
    CartItem item;
};

class Stack {
private:
    static const int SIZE = 100;
    Operation items[SIZE];
    int top;

public:
    Stack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == SIZE - 1;
    }

    void push(Operation op) {
        top++;
        items[top] = op;
    }

    Operation pop() {
        Operation op = items[top];
        top--;
        return op;
    }

    Operation peek() {
        return items[top];
    }

    void clear() {
        top = -1;
    }
};
