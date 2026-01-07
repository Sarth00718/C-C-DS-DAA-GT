#include <iostream>
using namespace std;

// Function to partition the array into two subarrays
int partition(int arr[], int low, int high) {
    // Choose the rightmost element as the pivot
    int pivot = arr[high];
    int i = (low - 1);  // Index of smaller element
    // Traverse through all elements, compare each one with the pivot
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;  // Increment the index of smaller element
            swap(arr[i], arr[j]);  // Swap if element is smaller than or equal to the pivot
        }
    }
    // Swap the pivot element with the element at (i + 1)
    swap(arr[i + 1], arr[high]);
    return i + 1;  // Return the partition index
}

// Function to implement Quick Sort recursively
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        // Partition the array and get the pivot index
        int pi = partition(arr, low, high);
        // Recursively sort the elements before and after partition
        quickSort(arr, low, pi - 1);  // Left subarray
        quickSort(arr, pi + 1, high); // Right subarray
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Original array: ";
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    cout << "Sorted array: ";
    printArray(arr, n);

    return 0;
}
