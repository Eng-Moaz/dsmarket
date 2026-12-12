#pragma once
#include <iostream>
#include <string>
#include <cassert>
using namespace std;

struct Customer
{
    string name;
    int priority;
    int arrival;
};

class priorityQueueType
{
public:
    priorityQueueType(int queueSize = 100);
    ~priorityQueueType();
    bool isEmpty() const;
    bool isFull() const;
    void insert(const Customer& newCustomer);
    Customer front() const;
    void deleteTop();
    bool updatePriority(string name, int newPriority);
    void print() const;

private:
    int maxQueueSize;
    int count;
    Customer *list;
    bool comesFirst(const Customer& a, const Customer& b) const;
    void heapifyUp(int index);
    void heapifyDown(int index);
};

priorityQueueType::priorityQueueType(int queueSize)
{
    maxQueueSize = queueSize;
    count = 0;
    list = new Customer[maxQueueSize];
}

priorityQueueType::~priorityQueueType()
{
    delete [] list;
}

bool priorityQueueType::isEmpty() const
{
    return (count == 0);
}

bool priorityQueueType::isFull() const
{
    return (count == maxQueueSize);
}

bool priorityQueueType::comesFirst(const Customer& a, const Customer& b) const
{
    if (a.priority != b.priority)
        return a.priority > b.priority;
    return a.arrival < b.arrival;
}

void priorityQueueType::heapifyUp(int index)
{
    int parent;
    Customer temp;

    while (index > 0)
    {
        parent = (index - 1) / 2;
        if (comesFirst(list[index], list[parent]))
        {
            temp = list[index];
            list[index] = list[parent];
            list[parent] = temp;
            index = parent;
        }
        else
            break;
    }
}

void priorityQueueType::heapifyDown(int index)
{
    int left, right, largest;
    Customer temp;

    while (true)
    {
        left = 2 * index + 1;
        right = 2 * index + 2;
        largest = index;

        if (left < count && comesFirst(list[left], list[largest]))
            largest = left;
        if (right < count && comesFirst(list[right], list[largest]))
            largest = right;

        if (largest == index)
            break;

        temp = list[index];
        list[index] = list[largest];
        list[largest] = temp;
        index = largest;
    }
}

void priorityQueueType::insert(const Customer& newCustomer)
{
    if (!isFull())
    {
        list[count] = newCustomer;
        heapifyUp(count);
        count++;
    }
    else
        cout << "Cannot add to a full queue." << endl;
}

Customer priorityQueueType::front() const
{
    assert(!isEmpty());
    return list[0];
}

void priorityQueueType::deleteTop()
{
    if (!isEmpty())
    {
        count--;
        list[0] = list[count];
        heapifyDown(0);
    }
    else
        cout << "Cannot remove from an empty queue." << endl;
}

bool priorityQueueType::updatePriority(string name, int newPriority)
{
    for (int i = 0; i < count; i++)
    {
        if (list[i].name == name)
        {
            list[i].priority = newPriority;
            heapifyUp(i);
            heapifyDown(i);
            return true;
        }
    }
    return false;
}

void priorityQueueType::print() const
{
    for (int i = 0; i < count; i++)
        cout << list[i].name << " (priority " << list[i].priority << ")" << endl;
}
