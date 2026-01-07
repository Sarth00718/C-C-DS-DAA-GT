#include <iostream>
using namespace std;

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void heapify(int arr[], int n, int i) {
    int largest = i;       // Initialize largest as root
    int left = 2 * i + 1;  // Left child
    int right = 2 * i + 2; // Right child

    // Check if left child exists and is greater than root
    if (left < n && arr[left] > arr[largest])
        largest = left;

    // Check if right child exists and is greater than largest so far
    if (right < n && arr[right] > arr[largest])
        largest = right;

    // If largest is not root
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest); // Recursively heapify the affected sub-tree
    }
}

void insertIntoHeap(int arr[], int& n, int key) {
    n++;            // Increase the size of the heap
    int i = n - 1;  // Insert at the last position
    arr[i] = key;   // Add the new element

    // Fix the max-heap property if it is violated
    while (i != 0 && arr[(i - 1) / 2] < arr[i]) {
        swap(&arr[i], &arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapSort(int arr[], int n) {
    // Build max-heap from the array
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    cout << "Heap built: ";
    printArray(arr, n);

    // Extract elements from heap one by one
    for (int i = n - 1; i >= 0; i--) {
        swap(&arr[0], &arr[i]); // Move current root to end
        heapify(arr, i, 0);     // Call max heapify on the reduced heap
    }
}

int main() {
    int n = 0;         // Initial heap size
    int arr[100];      // Array to represent the heap (large enough for multiple insertions)
    int choice, key;

    do {
        cout << "\nMenu:\n";
        cout << "1. Insert element into heap\n";
        cout << "2. Sort the heap\n";
        cout << "3. Display heap\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter the element to insert: ";
            cin >> key;
            insertIntoHeap(arr, n, key);
            cout << "Element inserted successfully.\n";
            break;

        case 2:
            if (n == 0) {
                cout << "Heap is empty, cannot sort.\n";
            } else {
                heapSort(arr, n);
                cout << "Heap sorted in ascending order.\n";
            }
            break;

        case 3:
            if (n == 0) {
                cout << "Heap is empty.\n";
            } else {
                cout << "Current heap: ";
                printArray(arr, n);
            }
            break;

        case 4:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}
