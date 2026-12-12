#pragma once
#include <iostream>
#include "NodeType.h"
using namespace std;

template <class Type>
class linkedListType
{
public:
    linkedListType();
    ~linkedListType();
    bool isEmptyList() const;
    int length() const;
    void insertLast(const Type& newItem);
    bool search(const Type& searchItem) const;
    void deleteNode(const Type& deleteItem);
    void print() const;
    void destroyList();

private:
    nodeType<Type> *first;
    nodeType<Type> *last;
    int count;
};

template <class Type>
linkedListType<Type>::linkedListType()
{
    first = NULL;
    last = NULL;
    count = 0;
}

template <class Type>
linkedListType<Type>::~linkedListType()
{
    destroyList();
}

template <class Type>
bool linkedListType<Type>::isEmptyList() const
{
    return (first == NULL);
}

template <class Type>
int linkedListType<Type>::length() const
{
    return count;
}

template <class Type>
void linkedListType<Type>::insertLast(const Type& newItem)
{
    nodeType<Type> *newNode;

    newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = NULL;

    if (first == NULL)
    {
        first = newNode;
        last = newNode;
    }
    else
    {
        last->link = newNode;
        last = newNode;
    }
    count++;
}

template <class Type>
bool linkedListType<Type>::search(const Type& searchItem) const
{
    nodeType<Type> *current;
    bool found = false;

    current = first;
    while (current != NULL && !found)
    {
        if (current->info == searchItem)
            found = true;
        else
            current = current->link;
    }
    return found;
}

template <class Type>
void linkedListType<Type>::deleteNode(const Type& deleteItem)
{
    nodeType<Type> *current;
    nodeType<Type> *trailCurrent;
    bool found;

    if (first == NULL)
        cout << "Cannot delete from an empty list." << endl;
    else if (first->info == deleteItem)
    {
        current = first;
        first = first->link;
        count--;
        if (first == NULL)
            last = NULL;
        delete current;
    }
    else
    {
        found = false;
        trailCurrent = first;
        current = first->link;

        while (current != NULL && !found)
        {
            if (current->info == deleteItem)
                found = true;
            else
            {
                trailCurrent = current;
                current = current->link;
            }
        }

        if (found)
        {
            trailCurrent->link = current->link;
            count--;
            if (last == current)
                last = trailCurrent;
            delete current;
        }
        else
            cout << "The item is not in the list." << endl;
    }
}

template <class Type>
void linkedListType<Type>::print() const
{
    nodeType<Type> *current;

    current = first;
    while (current != NULL)
    {
        cout << current->info << endl;
        current = current->link;
    }
}

template <class Type>
void linkedListType<Type>::destroyList()
{
    nodeType<Type> *temp;

    while (first != NULL)
    {
        temp = first;
        first = first->link;
        delete temp;
    }
    last = NULL;
    count = 0;
}
