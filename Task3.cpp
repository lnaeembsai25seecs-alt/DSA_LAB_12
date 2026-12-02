#include <iostream>

using namespace std;

void printArray(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; ++i) {
        cout << arr[i];
        if (i + 1 < n) cout << ", ";
    }
    cout << "]";
}

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; ++i) {
        dest[i] = src[i];
    }
}

// Required signature
void insertionSort(int arr[], int n) {
    long long comparisons = 0;
    long long shifts = 0;

    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        // Check j >= 0 before accessing arr[j]
        while (j >= 0) {
            ++comparisons; // Counts both true and stopping data comparisons
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                ++shifts;
                --j;
            }
            else {
                break;
            }
        }
        arr[j + 1] = key;

        cout << "  After i=" << i << " (key=" << key << " inserted at index " << (j + 1) << "): ";
        printArray(arr, n);
        cout << "\n";
    }

    cout << "Insertion Sort -> Comparisons: " << comparisons
        << ", Right Shifts: " << shifts << "\n";
}

int main() {
    const int n = 5;
    int mixed[n] = { 6, 2, 4, 5, 1 };
    int sorted[n] = { 1, 2, 4, 5, 6 };
    int reverseSorted[n] = { 6, 5, 4, 2, 1 };
    int nearlySorted[n] = { 1, 2, 4, 3, 5 };
    int work[n];

    cout << "=== Task 3: Mixed Input {6, 2, 4, 5, 1} ===\n";
    copyArray(mixed, work, n);
    insertionSort(work, n);

    cout << "\n=== Task 3: Sorted Input {1, 2, 4, 5, 6} ===\n";
    copyArray(sorted, work, n);
    insertionSort(work, n);

    cout << "\n=== Task 3: Reverse-Sorted Input {6, 5, 4, 2, 1} ===\n";
    copyArray(reverseSorted, work, n);
    insertionSort(work, n);

    cout << "\n=== Task 3: Nearly Sorted Input {1, 2, 4, 3, 5} ===\n";
    copyArray(nearlySorted, work, n);
    insertionSort(work, n);

    return 0;
}