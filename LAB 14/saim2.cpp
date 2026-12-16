
#include <iostream>
using namespace std;

void recursiveBubbleSort(int arr[], int n) {

    // Base condition
    if (n == 1) {
        return;
    }

    bool swapped = false;

    // Compare adjacent elements
    for (int i = 0; i < n - 1; i++) {

        if (arr[i] > arr[i + 1]) {

            int temp = arr[i];
            arr[i] = arr[i + 1];
            arr[i + 1] = temp;

            swapped = true;
        }
    }

    // Stop if array is already sorted
    if (swapped == false) {
        return;
    }

    // Recursive call
    recursiveBubbleSort(arr, n - 1);
}

int main() {

    int arr[] = {5000, 2000, 4000, 1000, 3000};

    int n = 5;

    cout << "Before Sorting: ";

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    recursiveBubbleSort(arr, n);

    cout << "\nAfter Sorting: ";

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}

