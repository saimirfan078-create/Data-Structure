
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

// Bubble Sort on Linked List
void bubbleSort(Node* head) {

    if (head == NULL) {
        return;
    }

    bool swapped;

    Node* current;
    Node* lastSorted = NULL;

    do {
        swapped = false;
        current = head;

        while (current->next != lastSorted) {

            if (current->data > current->next->data) {

                int temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;

                swapped = true;
            }

            current = current->next;
        }

        lastSorted = current;

    } while (swapped);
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

    bubbleSort(head);

    cout << "\nAfter Sorting:\n";
    display(head);

    return 0;
}

