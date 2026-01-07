#include <iostream>
#include <vector>
using namespace std;

// Function to count the number of set bits in a number
int countSetBits(int num) {
    int count = 0;
    while (num > 0) {
        count += (num & 1);
        num >>= 1;
    }
    return count;
}

// Function to sort the array using Bubble Sort based on set bits
void bubbleSortBySetBits(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            int setBitsJ = countSetBits(arr[j]);
            int setBitsJ1 = countSetBits(arr[j + 1]);

            // Compare by set bits; if equal, compare by value
            if (setBitsJ > setBitsJ1 || (setBitsJ == setBitsJ1 && arr[j] > arr[j + 1])) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int main() {
    int n;
    cout << "Enter the size of the array: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter the elements of the array: ";
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Sort the array using the custom Bubble Sort function
    bubbleSortBySetBits(arr);

    // Print the sorted array
    cout << "Array sorted by number of set bits: ";
    for (int num : arr) {
        cout << num << " ";
    }
    cout << endl;

    return 0;
}
