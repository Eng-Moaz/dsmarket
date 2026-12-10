#pragma once
#include <string>
#include <vector>
using namespace std;

struct Customer {
    int id;
    string name;
    int priority;
    int arrival;
};

class PriorityQueue {
private:
    static const int SIZE = 20;
    Customer heap[SIZE];
    int count;

    bool comesFirst(Customer a, Customer b) {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        return a.arrival < b.arrival;
    }

    void swapItems(int i, int j) {
        Customer temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!comesFirst(heap[i], heap[parent]))
                break;
            swapItems(i, parent);
            i = parent;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < count && comesFirst(heap[left], heap[best]))
                best = left;
            if (right < count && comesFirst(heap[right], heap[best]))
                best = right;
            if (best == i)
                break;

            swapItems(i, best);
            i = best;
        }
    }

public:
    PriorityQueue() {
        count = 0;
    }

    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == SIZE;
    }

    void insert(Customer c) {
        heap[count] = c;
        heapifyUp(count);
        count++;
    }

    Customer extractTop() {
        Customer top = heap[0];
        count--;
        heap[0] = heap[count];
        heapifyDown(0);
        return top;
    }

    Customer peek() {
        return heap[0];
    }

    bool updatePriority(int id, int newPriority) {
        for (int i = 0; i < count; i++) {
            if (heap[i].id == id) {
                heap[i].priority = newPriority;
                heapifyUp(i);
                heapifyDown(i);
                return true;
            }
        }
        return false;
    }

    vector<Customer> getAll() {
        vector<Customer> result;
        for (int i = 0; i < count; i++)
            result.push_back(heap[i]);
        return result;
    }
};
