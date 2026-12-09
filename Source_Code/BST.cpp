#include "BST.h" 
#include <iostream>
using namespace std ;

BST::BST() {
    root = NULL;
    count = 0; 
}

BSTNode* BST::insertRec(BSTNode* node, const Patient& p) {
    if (node == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = p;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    } 
    if (p.id < node->data.id) {
        node->left = insertRec(node->left, p);
    } else if (p.id > node->data.id) {
        node->right = insertRec(node->right, p);
    }
    return node;
}

bool BST::insert(const Patient& p) {
    if (search(p.id) != NULL) {
        return false; 
    }   
    root = insertRec(root, p);
    count++ ;
    cout << "Patient added successfully." << endl; 
    return true;
}

Patient* BST::search(int id) const {
    BSTNode* current = root;
    while (current != NULL) {
        if (id == current->data.id) {
            return &(current->data);
        } else if (id < current->data.id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL; 
} 

BSTNode* BST::findMin(BSTNode* node) const {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }
    return node;
}

BSTNode* BST::removeRec(BSTNode* node, int id) {
    if (node == NULL) {
        return NULL;
    }
    if (id < node->data.id) {
        node->left = removeRec(node->left, id);
    } else if (id > node->data.id) {
        node->right = removeRec(node->right, id);
    } else {
        if (node->left == NULL) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == NULL) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        BSTNode* temp = findMin(node->right); 
        node->data = temp->data; 
        node->right = removeRec(node->right, temp->data.id);
    }
    return node;
}

bool BST::remove(int id) {
    if (search(id) == NULL) {
        cout << "Patient not found." << endl;  
        return false;
    }
    root = removeRec(root, id);
    count--;
    cout << "Patient removed successfully." << endl;
    return true;
} 

void BST::inorderRec(BSTNode* node) const {
    if (node == NULL) {
        return;
    }
    inorderRec(node->left);
    cout << node->data.id << " - " << node->data.name << endl ;
    inorderRec(node->right);
}

void BST::inorder() const {
    if (isEmpty()) {
        cout << "BST is empty." << endl;
        return;
    }
    cout << "\n----Inorder Traversal----\n" << endl;
    inorderRec(root); 
}

void BST::preorderRec(BSTNode* node) const {
    if (node == NULL) {
        return;
    }
    cout << node->data.id << " - " << node->data.name << endl ;
    preorderRec(node->left);
    preorderRec(node->right);
}

void BST::preorder() const {
    if (isEmpty()) {
        cout << "BST is empty." << endl;
        return;
    }
    cout << "\n----Preorder Traversal----\n" << endl;
    preorderRec(root);
}

bool BST::isEmpty() const {
    return root == NULL;
} 

int BST::size() const {
    return count;
}

void BST::destroy(BSTNode* node) {
    if (node == NULL) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
} 

BST::~BST() {
    destroy(root);
    root = NULL ;
    count = 0 ;

}



