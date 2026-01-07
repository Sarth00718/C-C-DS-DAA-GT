#include <iostream>
using namespace std;

void maxHeapify(int A[], int n, int i) {
    int largest = i;
    int l = 2 * i;       // left child
    int r = 2 * i + 1;   // right child

    if (l <= n && A[l] > A[largest])
        largest = l;

    if (r <= n && A[r] > A[largest])
        largest = r;

    if (largest != i) {
        swap(A[i], A[largest]);
        maxHeapify(A, n, largest);
    }
}

void heapSort(int A[], int n) {
    
    for (int i = n / 2; i >= 1; i--)
        maxHeapify(A, n, i);

    for (int i = n; i >= 2; i--) {
        swap(A[1], A[i]);
        maxHeapify(A, i - 1, 1);
    }
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int A[n + 1];

    cout << "Enter " << n << " elements:\n";
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    heapSort(A, n);

    cout << "Sorted array:\n";
    for (int i = 1; i <= n; i++) {
        cout << A[i] << " ";
    }
    cout << endl;

    return 0;
}
