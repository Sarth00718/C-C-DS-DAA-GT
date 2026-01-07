#include <iostream>
using namespace std;

int binarySearch(int arr[], int n, int x) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == x) {
            return mid; 
        } 
        else if (arr[mid] < x) {
            low = mid + 1; 
        } 
        else {
            high = mid - 1; 
        }
    }
    return -1; 
}

int main() {
    int n, x;
    
    cout << "Enter the number of elements in the list: ";
    cin >> n;

    int arr[n];
    
    cout << "Enter the elements in ascending order:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Enter the value to search for: ";
    cin >> x;

    int result = binarySearch(arr, n, x);
    if (result != -1) {
        cout << "Element found at index " << result << endl;
    } else {
        cout << "Element not found in the list." << endl;
    }

    return 0;
}
