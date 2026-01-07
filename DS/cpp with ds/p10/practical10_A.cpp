#include <iostream>
#include <cstdlib>
#include <ctime> // For clock_t, clock, CLOCKS_PER_SEC

using namespace std;

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " "; 
    }
    cout << endl; 
}

// Function to perform Selection Sort on an array
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) { // Iterate through the array
        int minIndex = i; // Assume the current index has the minimum value
        for (int j = i + 1; j < n; ++j) { // Find the smallest element in the remaining array
            if (arr[j] < arr[minIndex]) {
                minIndex = j; // Update the minimum index if a smaller element is found
            }
        }
        swap(arr[i], arr[minIndex]); // Swap the smallest element with the current element

        // Print the array after each step
        cout << "Step " << i + 1 << ": ";
        printArray(arr, n);
    }

    cout << "Time Complexity of Selection Sort: O(n^2) [All cases]" << endl;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // Choose the last element as the pivot
    int i = low - 1; // Pointer for the smaller element
    for (int j = low; j < high; ++j) { // Iterate through the array
        if (arr[j] < pivot) { // If the current element is smaller than the pivot
            ++i;
            swap(arr[i], arr[j]); // Move the smaller element to the left
        }
    }
    swap(arr[i + 1], arr[high]); // Place the pivot in its correct position
    return i + 1; // Return the index of the pivot
}

// Recursive Quick Sort function
void quickSort(int arr[], int low, int high, int n) {
    if (low < high) { // Base case: If the array has more than one element
        int pi = partition(arr, low, high); // Partition the array

        // Print the array after partitioning
        cout << "Array after partitioning: ";
        printArray(arr, n);

        quickSort(arr, low, pi - 1, n); // Recursively sort the left subarray
        quickSort(arr, pi + 1, high, n); // Recursively sort the right subarray
    }
}

int main() {
    int n, choice; // Variables to store the number of elements and user's choice
    cout << "Enter the number of elements: ";
    cin >> n;

    int arr[n]; // Array to store the elements
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; ++i) {
        cin >> arr[i]; // Input elements from the user
    }

    cout << "Original Array: ";
    printArray(arr, n); // Display the original array

    do {
        // Display menu options
        cout << "\nChoose a sorting algorithm:" << endl;
        cout << "1. Selection Sort" << endl;
        cout << "2. Quick Sort" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: { // Selection Sort
                int selectionArr[n]; // Create a copy of the array
                for (int i = 0; i < n; ++i) {
                    selectionArr[i] = arr[i];
                }

                clock_t start = clock(); // Start the timer
                selectionSort(selectionArr, n); // Call Selection Sort
                clock_t end = clock(); // Stop the timer

                // Calculate the time taken and display the sorted array
                double time_taken = double(end - start) / double(CLOCKS_PER_SEC);
                cout << "Array after Selection Sort: ";
                printArray(selectionArr, n);
                cout << "Time taken by Selection Sort: " << time_taken << " seconds" << endl;
                break;
            }
            case 2: { // Quick Sort
                int quickArr[n]; // Create a copy of the array
                for (int i = 0; i < n; ++i) {
                    quickArr[i] = arr[i];
                }

                clock_t start = clock(); // Start the timer
                quickSort(quickArr, 0, n - 1, n); // Call Quick Sort
                clock_t end = clock(); // Stop the timer

                // Calculate the time taken and display the sorted array
                double time_taken = double(end - start) / double(CLOCKS_PER_SEC);
                cout << "Array after Quick Sort: ";
                printArray(quickArr, n);
                cout << "Time taken by Quick Sort: " << time_taken << " seconds" << endl;

                // Inform user about Quick Sort's time complexity
                cout << "Time Complexity of Quick Sort (Best & Average Case): O(n log n)" << endl;
                cout << "Time Complexity of Quick Sort (Worst Case): O(n^2)" << endl;
                break;
            }
            case 3: // Exit the program
                cout << "Exiting" << endl;
                break;
            default: // Invalid choice
                cout << "Invalid choice! Please select either 1 or 2." << endl;
        }
    } while (choice != 3); // Continue until the user chooses to exit

    return 0;
}
