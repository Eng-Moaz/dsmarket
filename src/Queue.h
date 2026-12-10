#pragma once
#include <vector>
using namespace std;

template <typename T>
class Queue {
private:
    static const int SIZE = 20;
    T items[SIZE];
    int frontIndex;
    int rearIndex;
    int count;

public:
    Queue() {
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == SIZE;
    }

    void enqueue(T item) {
        rearIndex = (rearIndex + 1) % SIZE;
        items[rearIndex] = item;
        count++;
    }

    T dequeue() {
        T item = items[frontIndex];
        frontIndex = (frontIndex + 1) % SIZE;
        count--;
        return item;
    }

    T front() {
        return items[frontIndex];
    }

    T back() {
        return items[rearIndex];
    }

    int size() {
        return count;
    }

    vector<T> getAll() {
        vector<T> result;
        for (int i = 0; i < count; i++)
            result.push_back(items[(frontIndex + i) % SIZE]);
        return result;
    }
};
