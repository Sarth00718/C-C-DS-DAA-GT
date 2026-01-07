#include <iostream>
#include <ctime> // For clock_t, clock, CLOCKS_PER_SEC

using namespace std;

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        int temp[50];
        int i = left, j = mid + 1, k = 0;

        while (i <= mid && j <= right) {
            if (arr[i] < arr[j]) {
                temp[k++] = arr[i++];
            } else {
                temp[k++] = arr[j++];
            }
        }

        while (i <= mid) temp[k++] = arr[i++];
        while (j <= right) temp[k++] = arr[j++];

        for (i = left, k = 0; i <= right; i++, k++) {
            arr[i] = temp[k];
        }

        cout << "After merging from index " << left << " to " << right << ": ";
        printArray(arr, right + 1);
    }
}

int main() {
    int n;
    cout << "Enter the number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter array elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "\nSorting process:\n";
    clock_t start = clock();
    mergeSort(arr, 0, n - 1);
    clock_t end = clock();
    
    cout << "\nSorted array is: ";
    printArray(arr, n);

    double time_taken = double(end - start) / double(CLOCKS_PER_SEC);
    cout << "Time taken by merge sort: " << time_taken << " seconds" << endl;

    cout << "Time Complexity of Merge Sort (Best, Worst, and Average Case): O(n log n)" << endl;

    return 0;
}
