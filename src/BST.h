#pragma once
#include <iostream>
using namespace std;

template <class elemType>
struct binaryTreeNode
{
    elemType info;
    binaryTreeNode<elemType> *llink;
    binaryTreeNode<elemType> *rlink;
};

template <class elemType>
class bSearchTreeType
{
public:
    bSearchTreeType();
    ~bSearchTreeType();
    bool isEmpty() const;
    bool search(const elemType& searchItem) const;
    void insert(const elemType& insertItem);
    void inorderTraversal() const;

private:
    binaryTreeNode<elemType> *root;
    void inorder(binaryTreeNode<elemType> *p) const;
    void destroy(binaryTreeNode<elemType>* &p);
};

template <class elemType>
bSearchTreeType<elemType>::bSearchTreeType()
{
    root = NULL;
}

template <class elemType>
bSearchTreeType<elemType>::~bSearchTreeType()
{
    destroy(root);
}

template <class elemType>
bool bSearchTreeType<elemType>::isEmpty() const
{
    return (root == NULL);
}

template <class elemType>
bool bSearchTreeType<elemType>::search(const elemType& searchItem) const
{
    binaryTreeNode<elemType> *current;
    bool found = false;

    current = root;
    while (current != NULL && !found)
    {
        if (current->info == searchItem)
            found = true;
        else if (current->info > searchItem)
            current = current->llink;
        else
            current = current->rlink;
    }
    return found;
}

template <class elemType>
void bSearchTreeType<elemType>::insert(const elemType& insertItem)
{
    binaryTreeNode<elemType> *current;
    binaryTreeNode<elemType> *trailCurrent = NULL;
    binaryTreeNode<elemType> *newNode;

    newNode = new binaryTreeNode<elemType>;
    newNode->info = insertItem;
    newNode->llink = NULL;
    newNode->rlink = NULL;

    if (root == NULL)
        root = newNode;
    else
    {
        current = root;
        while (current != NULL)
        {
            trailCurrent = current;
            if (current->info == insertItem)
            {
                cout << "The item is already in the tree." << endl;
                delete newNode;
                return;
            }
            else if (current->info > insertItem)
                current = current->llink;
            else
                current = current->rlink;
        }

        if (trailCurrent->info > insertItem)
            trailCurrent->llink = newNode;
        else
            trailCurrent->rlink = newNode;
    }
}

template <class elemType>
void bSearchTreeType<elemType>::inorderTraversal() const
{
    inorder(root);
}

template <class elemType>
void bSearchTreeType<elemType>::inorder(binaryTreeNode<elemType> *p) const
{
    if (p != NULL)
    {
        inorder(p->llink);
        cout << p->info << endl;
        inorder(p->rlink);
    }
}

template <class elemType>
void bSearchTreeType<elemType>::destroy(binaryTreeNode<elemType>* &p)
{
    if (p != NULL)
    {
        destroy(p->llink);
        destroy(p->rlink);
        delete p;
        p = NULL;
    }
}
