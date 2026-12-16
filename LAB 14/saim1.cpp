
#include <iostream>
using namespace std;

// Recursive Bubble Sort Function
void recursiveBubbleSort(int arr[], int n) {

    // Base Condition
    if (n == 1) {
        return;
    }

    // Compare adjacent elements
    for (int i = 0; i < n - 1; i++) {

        if (arr[i] > arr[i + 1]) {

            // Swap elements
            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;
        }
    }

    // Recursive Call
    recursiveBubbleSort(arr, n - 1);
}

// Display Array
void display(int arr[], int n) {

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int main() {

    int arr[] = {5000, 2000, 4000, 1000, 3000};

    int n = 5;

    cout << "Before Sorting: ";
    display(arr, n);

    recursiveBubbleSort(arr, n);

    cout << "After Sorting: ";
    display(arr, n);

    return 0;
}

