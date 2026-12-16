
#include <iostream>
#include <algorithm>
using namespace std;

// Node structure
struct Node {
    int data;
    Node* left;
    Node* right;
    int height;
};

// Get height of node
int height(Node* node) {
    if (node == NULL)
        return 0;

    return node->height;
}

// Get balance factor
int getBalance(Node* node) {
    if (node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}

// Create new node
Node* createNode(int value) {
    Node* newNode = new Node();

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;

    return newNode;
}

// LL Rotation (Right Rotation)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    cout << "LL Rotation Applied!" << endl;

    return x;
}

// RR Rotation (Left Rotation)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    cout << "RR Rotation Applied!" << endl;

    return y;
}

// Insert node in AVL Tree
Node* insertNode(Node* node, int value) {

    // Normal BST insertion
    if (node == NULL)
        return createNode(value);

    if (value < node->data)
        node->left = insertNode(node->left, value);

    else if (value > node->data)
        node->right = insertNode(node->right, value);

    else
        return node;

    // Update height
    node->height = 1 + max(height(node->left), height(node->right));

    // Check balance factor
    int balance = getBalance(node);

    // LL Case
    if (balance > 1 && value < node->left->data)
        return rightRotate(node);

    // RR Case
    if (balance < -1 && value > node->right->data)
        return leftRotate(node);

    // LR Case
    if (balance > 1 && value > node->left->data) {
        node->left = leftRotate(node->left);
        cout << "LR Rotation Applied!" << endl;
        return rightRotate(node);
    }

    // RL Case
    if (balance < -1 && value < node->right->data) {
        node->right = rightRotate(node->right);
        cout << "RL Rotation Applied!" << endl;
        return leftRotate(node);
    }

    return node;
}

// Find minimum value node
Node* minValueNode(Node* node) {
    Node* current = node;

    while (current->left != NULL)
        current = current->left;

    return current;
}

// Delete node from AVL Tree
Node* deleteNode(Node* root, int value) {

    if (root == NULL)
        return root;

    // Normal BST deletion
    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {

        if (root->left == NULL || root->right == NULL) {

            Node* temp = root->left ? root->left : root->right;

            if (temp == NULL) {
                temp = root;
                root = NULL;
            }
            else {
                *root = *temp;
            }

            delete temp;
        }

        else {
            Node* temp = minValueNode(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    if (root == NULL)
        return root;

    // Update height
    root->height = 1 + max(height(root->left), height(root->right));

    // Check balance
    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    // LR Case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RR Case
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    // RL Case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Search node
bool searchNode(Node* root, int value) {

    if (root == NULL)
        return false;

    if (root->data == value)
        return true;

    if (value < root->data)
        return searchNode(root->left, value);

    return searchNode(root->right, value);
}

// Inorder Traversal
void inorder(Node* root) {

    if (root != NULL) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

// Preorder Traversal
void preorder(Node* root) {

    if (root != NULL) {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

// Display tree structure
void displayTree(Node* root, int space = 0) {

    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;

    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    displayTree(root->left, space);
}

// Main function
int main() {

    Node* root = NULL;

    int choice, value;

    do {

        cout << "\n===== AVL TREE MENU =====" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Node" << endl;
        cout << "4. Inorder Traversal" << endl;
        cout << "5. Preorder Traversal" << endl;
        cout << "6. Display Tree" << endl;
        cout << "7. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter value to insert: ";
                cin >> value;

                root = insertNode(root, value);

                cout << "Node inserted successfully!" << endl;
                break;

            case 2:
                cout << "Enter value to delete: ";
                cin >> value;

                root = deleteNode(root, value);

                cout << "Delete operation completed!" << endl;
                break;

            case 3:
                cout << "Enter value to search: ";
                cin >> value;

                if (searchNode(root, value))
                    cout << "Value found!" << endl;
                else
                    cout << "Value not found!" << endl;

                break;

            case 4:
                cout << "Inorder Traversal: ";
                inorder(root);
                cout << endl;
                break;

            case 5:
                cout << "Preorder Traversal: ";
                preorder(root);
                cout << endl;
                break;

            case 6:
                cout << "\nAVL Tree Structure:\n";
                displayTree(root);
                cout << endl;
                break;

            case 7:
                cout << "Program ended!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 7);

    return 0;
}

