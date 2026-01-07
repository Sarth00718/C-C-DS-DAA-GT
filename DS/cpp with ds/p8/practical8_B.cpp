#include <iostream>
using namespace std;

int main() {
    int n, element;
    bool found = false;

    cout << "Enter the number of elements in the array: ";
    cin >> n;

    int arr[n];
    cout << "Enter the elements of the array:" << endl;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Enter the element to search for: ";
    cin >> element;

    for (int i = 0; i < n; i++) {
        if (arr[i] == element) {
            cout << "Element found at index " << i << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "Element not found in the array." << endl;
    }
    return 0;
}
