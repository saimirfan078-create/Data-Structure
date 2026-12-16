
#include <iostream>
using namespace std;

// Node Structure
struct Node {
    int data;
    Node* next;
};

// Insert Node at End
void insert(Node*& head, int value) {

    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Display Linked List
void display(Node* head) {

    Node* temp = head;

    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }

    cout << "NULL" << endl;
}

// Selection Sort on Linked List
void selectionSort(Node* head) {

    Node* current = head;

    while (current != NULL) {

        Node* minNode = current;
        Node* temp = current->next;

        // Find minimum element
        while (temp != NULL) {

            if (temp->data < minNode->data) {
                minNode = temp;
            }

            temp = temp->next;
        }

        // Swap data
        if (minNode != current) {

            int value = current->data;
            current->data = minNode->data;
            minNode->data = value;
        }

        current = current->next;
    }
}

// Main Function
int main() {

    Node* head = NULL;

    insert(head, 50);
    insert(head, 20);
    insert(head, 40);
    insert(head, 10);
    insert(head, 30);

    cout << "Before Sorting:\n";
    display(head);

    selectionSort(head);

    cout << "\nAfter Selection Sort:\n";
    display(head);

    return 0;
}

