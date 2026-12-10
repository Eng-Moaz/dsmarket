#pragma once
#include <vector>
#include "Product.h"
using namespace std;

class BST {
private:
    struct Node {
        Product data;
        Node* left;
        Node* right;
    };

    Node* root;

    Node* insert(Node* node, Product p) {
        if (node == nullptr) {
            Node* newNode = new Node;
            newNode->data = p;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }

        if (p.name < node->data.name)
            node->left = insert(node->left, p);
        else
            node->right = insert(node->right, p);
        return node;
    }

    void inorder(Node* node, vector<Product>& result) {
        if (node == nullptr)
            return;
        inorder(node->left, result);
        result.push_back(node->data);
        inorder(node->right, result);
    }

    void destroy(Node* node) {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        destroy(root);
    }

    void insert(Product p) {
        root = insert(root, p);
    }

    Product* search(string name) {
        Node* current = root;
        while (current != nullptr) {
            if (name == current->data.name)
                return &current->data;
            if (name < current->data.name)
                current = current->left;
            else
                current = current->right;
        }
        return nullptr;
    }

    vector<Product> inorder() {
        vector<Product> result;
        inorder(root, result);
        return result;
    }
};
