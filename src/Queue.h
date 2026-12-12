#pragma once
#include <iostream>
#include <cassert>
using namespace std;

template <class Type>
class queueType
{
public:
    queueType(int queueSize = 100);
    ~queueType();
    void initializeQueue();
    bool isEmptyQueue() const;
    bool isFullQueue() const;
    Type front() const;
    Type back() const;
    void addQueue(const Type& newElement);
    void deleteQueue();

private:
    int maxQueueSize;
    int count;
    int queueFront;
    int queueRear;
    Type *list;
};

template <class Type>
queueType<Type>::queueType(int queueSize)
{
    maxQueueSize = queueSize;
    queueFront = 0;
    queueRear = maxQueueSize - 1;
    count = 0;
    list = new Type[maxQueueSize];
}

template <class Type>
queueType<Type>::~queueType()
{
    delete [] list;
}

template <class Type>
void queueType<Type>::initializeQueue()
{
    queueFront = 0;
    queueRear = maxQueueSize - 1;
    count = 0;
}

template <class Type>
bool queueType<Type>::isEmptyQueue() const
{
    return (count == 0);
}

template <class Type>
bool queueType<Type>::isFullQueue() const
{
    return (count == maxQueueSize);
}

template <class Type>
Type queueType<Type>::front() const
{
    assert(!isEmptyQueue());
    return list[queueFront];
}

template <class Type>
Type queueType<Type>::back() const
{
    assert(!isEmptyQueue());
    return list[queueRear];
}

template <class Type>
void queueType<Type>::addQueue(const Type& newElement)
{
    if (!isFullQueue())
    {
        queueRear = (queueRear + 1) % maxQueueSize;
        count++;
        list[queueRear] = newElement;
    }
    else
        cout << "Cannot add to a full queue." << endl;
}

template <class Type>
void queueType<Type>::deleteQueue()
{
    if (!isEmptyQueue())
    {
        count--;
        queueFront = (queueFront + 1) % maxQueueSize;
    }
    else
        cout << "Cannot remove from an empty queue." << endl;
}
