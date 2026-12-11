// Binary Search Tree: fast lookup of a student record by ID
#pragma once
#include "records.h"

struct Node {
    int id;
    Student* record;        // points to the node in the linked list
    Node* left;
    Node* right;
};

Node* insertNode(Node* root, Student* record);
Student* searchNode(Node* root, int id);
Node* deleteNode(Node* root, int id);
void inorder(Node* root);
void clearTree(Node* root);

// ---------- Implementation ----------

// Average O(log n), worst O(n)
Node* insertNode(Node* root, Student* record) {
    if (root == nullptr)
        return new Node{ record->id, record, nullptr, nullptr };
    if (record->id < root->id)
        root->left = insertNode(root->left, record);
    else if (record->id > root->id)
        root->right = insertNode(root->right, record);
    return root;
}

// Returns nullptr if the ID is not found
Student* searchNode(Node* root, int id) {
    if (root == nullptr) return nullptr;
    if (id == root->id) return root->record;
    if (id < root->id) return searchNode(root->left, id);
    return searchNode(root->right, id);
}

// Three cases: no child, one child, two children
Node* deleteNode(Node* root, int id) {
    if (root == nullptr) return nullptr;

    if (id < root->id) {
        root->left = deleteNode(root->left, id);
    } else if (id > root->id) {
        root->right = deleteNode(root->right, id);
    } else {
        if (root->left == nullptr) {
            Node* child = root->right;
            delete root;
            return child;
        }
        if (root->right == nullptr) {
            Node* child = root->left;
            delete root;
            return child;
        }
        // Two children: copy the inorder successor, then delete it
        Node* successor = root->right;
        while (successor->left != nullptr)
            successor = successor->left;
        root->id = successor->id;
        root->record = successor->record;
        root->right = deleteNode(root->right, successor->id);
    }
    return root;
}

// Prints students sorted by ID - O(n)
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    printStudent(root->record);
    inorder(root->right);
}

void clearTree(Node* root) {
    if (root == nullptr) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
}