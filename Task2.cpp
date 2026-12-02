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
void selectionSort(int arr[], int n) {
    long long comparisons = 0;
    long long swaps = 0;

    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            ++comparisons;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }

        // Swap only when the minimum is at a different index
        if (minIdx != i) {
            int temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
            ++swaps;
        }

        cout << "  After pass " << (i + 1) << " (min index " << minIdx << "): ";
        printArray(arr, n);
        cout << "\n";
    }

    cout << "Selection Sort -> Comparisons: " << comparisons
        << ", Swaps: " << swaps << "\n";
}

int main() {
    const int n = 5;
    int mixed[n] = { 6, 2, 4, 5, 1 };
    int sorted[n] = { 1, 2, 4, 5, 6 };
    int work[n];

    cout << "=== Task 2: Mixed Input {6, 2, 4, 5, 1} ===\n";
    copyArray(mixed, work, n);
    selectionSort(work, n);

    cout << "\n=== Task 2: Sorted Input {1, 2, 4, 5, 6} ===\n";
    copyArray(sorted, work, n);
    selectionSort(work, n);

    return 0;
}