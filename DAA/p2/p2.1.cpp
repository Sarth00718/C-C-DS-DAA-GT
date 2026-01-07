#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>
#include <string>

using namespace std;

int getSize(const vector<int>& arr) {
    int count = 0;
    for (auto val : arr) count++;
    return count;
}

void manualSwap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}


void selectionSortIterative(vector<int>& arr) {
    int n = getSize(arr);
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        manualSwap(arr[i], arr[min_idx]);
    }
}

void selectionSortRecursive(vector<int>& arr, int start, int n) {
    if (start >= n - 1) return;
    int min_idx = start;
    for (int j = start + 1; j < n; j++) {
        if (arr[j] < arr[min_idx]) {
            min_idx = j;
        }
    }
    manualSwap(arr[start], arr[min_idx]);
    selectionSortRecursive(arr, start + 1, n);
}

void insertionSortIterative(vector<int>& arr) {
    int n = getSize(arr);
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void insertionSortRecursive(vector<int>& arr, int n) {
    if (n <= 1) return;
    insertionSortRecursive(arr, n - 1);
    int key = arr[n - 1];
    int j = n - 2;
    while (j >= 0 && arr[j] > key) {
        arr[j + 1] = arr[j];
        j--;
    }
    arr[j + 1] = key;
}

void bubbleSortIterative(vector<int>& arr) {
    int n = getSize(arr);
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                manualSwap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubbleSortRecursive(vector<int>& arr, int n) {
    if (n <= 1) return;
    for (int j = 0; j < n - 1; j++) {
        if (arr[j] > arr[j + 1]) {
            manualSwap(arr[j], arr[j + 1]);
        }
    }
    bubbleSortRecursive(arr, n - 1);
}



vector<int> generateRandomArray(int n, int min_val, int max_val) {
    vector<int> arr(n);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(min_val, max_val);
    for (int i = 0; i < n; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

vector<int> generateSortedArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = i;
    }
    return arr;
}

vector<int> generateReverseSortedArray(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        arr[i] = n - i - 1;
    }
    return arr;
}

// Time Measurement Functions

double measureTime(void (*sortFunc)(vector<int>&), vector<int> arr) {
    auto start = chrono::high_resolution_clock::now();
    sortFunc(arr);
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end - start).count();
}

double measureTimeRecursiveStartN(void (*sortFunc)(vector<int>&, int, int), vector<int> arr, int start, int n) {
    auto start_time = chrono::high_resolution_clock::now();
    sortFunc(arr, start, n);
    auto end_time = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end_time - start_time).count();
}

double measureTimeRecursiveN(void (*sortFunc)(vector<int>&, int), vector<int> arr, int n) {
    auto start_time = chrono::high_resolution_clock::now();
    sortFunc(arr, n);
    auto end_time = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end_time - start_time).count();
}

// Main Function

int main() {
    ofstream outFile("res.csv");
    outFile << "n,Pattern,Algorithm,Time(ms)\n";

    vector<int> sizes = {500, 1000, 2000, 5000, 10000, 15000, 20000};
    vector<string> patterns = {"Random", "Sorted", "ReverseSorted"};

    for (int n : sizes) {
        for (const string& pattern : patterns) {
            vector<int> arr;

            if (pattern == "Random") arr = generateRandomArray(n, 0, 10000);
            else if (pattern == "Sorted") arr = generateSortedArray(n);
            else arr = generateReverseSortedArray(n);

            vector<int> arr_copy;

            arr_copy = arr;
            outFile << n << "," << pattern << ",SelectionSortIterative," << measureTime(selectionSortIterative, arr_copy) << "\n";

            arr_copy = arr;
            outFile << n << "," << pattern << ",SelectionSortRecursive," << measureTimeRecursiveStartN(selectionSortRecursive, arr_copy, 0, getSize(arr_copy)) << "\n";

            arr_copy = arr;
            outFile << n << "," << pattern << ",InsertionSortIterative," << measureTime(insertionSortIterative, arr_copy) << "\n";

            arr_copy = arr;
            outFile << n << "," << pattern << ",InsertionSortRecursive," << measureTimeRecursiveN(insertionSortRecursive, arr_copy, getSize(arr_copy)) << "\n";

            arr_copy = arr;
            outFile << n << "," << pattern << ",BubbleSortIterative," << measureTime(bubbleSortIterative, arr_copy) << "\n";

            arr_copy = arr;
            outFile << n << "," << pattern << ",BubbleSortRecursive," << measureTimeRecursiveN(bubbleSortRecursive, arr_copy, getSize(arr_copy)) << "\n";
        }
    }

    outFile.close();
    cout << "Results written to res.csv\n";
    return 0;
}
