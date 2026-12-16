
#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    int data;
    Node* next;
};

Node* table[SIZE];

// Hash Function
int hashFunction(int key) {
    return key % SIZE;
}

// Insert Method
void insert(int key) {
    int index = hashFunction(key);

    Node* newNode = new Node;
    newNode->data = key;
    newNode->next = table[index];

    table[index] = newNode;
}

// Delete Method
void deleteKey(int key) {
    int index = hashFunction(key);

    Node* current = table[index];
    Node* previous = NULL;

    while (current != NULL) {

        if (current->data == key) {

            if (previous == NULL) {
                table[index] = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;

            cout << key << " deleted successfully.\n";
            return;
        }

        previous = current;
        current = current->next;
    }

    cout << key << " not found.\n";
}

int main() {

    for (int i = 0; i < SIZE; i++) {
        table[i] = NULL;
    }

    insert(10);
    insert(20);
    insert(30);
    insert(15);

    deleteKey(20);
    deleteKey(50);

    return 0;
}

