#pragma once
#include <iostream>
#include "NodeType.h"
#include "Product.h"
#include "BST.h"
using namespace std;

class hashTableType
{
public:
    hashTableType();
    ~hashTableType();
    bool insert(const Product& item);
    Product* search(int id);
    bool update(int id, double newPrice, int newQuantity);
    bool remove(int id);
    void copyToTree(bSearchTreeType<Product>& tree);

private:
    static const int HTSize = 13;
    nodeType<Product> *HT[HTSize];
    int hashFunction(int id);
};

hashTableType::hashTableType()
{
    for (int i = 0; i < HTSize; i++)
        HT[i] = NULL;
}

hashTableType::~hashTableType()
{
    nodeType<Product> *temp;

    for (int i = 0; i < HTSize; i++)
    {
        while (HT[i] != NULL)
        {
            temp = HT[i];
            HT[i] = HT[i]->link;
            delete temp;
        }
    }
}

int hashTableType::hashFunction(int id)
{
    if (id < 0)
        id = -id;
    return id % HTSize;
}

bool hashTableType::insert(const Product& item)
{
    nodeType<Product> *newNode;
    nodeType<Product> *current;
    int index;

    if (search(item.id) != NULL)
        return false;

    newNode = new nodeType<Product>;
    newNode->info = item;
    newNode->link = NULL;

    index = hashFunction(item.id);
    if (HT[index] == NULL)
        HT[index] = newNode;
    else
    {
        current = HT[index];
        while (current->link != NULL)
            current = current->link;
        current->link = newNode;
    }
    return true;
}

Product* hashTableType::search(int id)
{
    nodeType<Product> *current;

    current = HT[hashFunction(id)];
    while (current != NULL)
    {
        if (current->info.id == id)
            return &current->info;
        current = current->link;
    }
    return NULL;
}

bool hashTableType::update(int id, double newPrice, int newQuantity)
{
    Product *p = search(id);

    if (p == NULL)
        return false;

    p->price = newPrice;
    p->quantity = newQuantity;
    return true;
}

bool hashTableType::remove(int id)
{
    nodeType<Product> *current;
    nodeType<Product> *trailCurrent;
    int index = hashFunction(id);

    current = HT[index];
    trailCurrent = NULL;

    while (current != NULL)
    {
        if (current->info.id == id)
        {
            if (trailCurrent == NULL)
                HT[index] = current->link;
            else
                trailCurrent->link = current->link;
            delete current;
            return true;
        }
        trailCurrent = current;
        current = current->link;
    }
    return false;
}

void hashTableType::copyToTree(bSearchTreeType<Product>& tree)
{
    nodeType<Product> *current;

    for (int i = 0; i < HTSize; i++)
    {
        current = HT[i];
        while (current != NULL)
        {
            tree.insert(current->info);
            current = current->link;
        }
    }
}
