#include <iostream>

using namespace std;

// Global/file-scoped counters & array size for clean trace printing
long long g_pivotComparisons = 0;
int g_totalN = 0;

void printArrayWithPivot(const int arr[], int n, int pivotIdx) {
    cout << "[";
    for (int i = 0; i < n; ++i) {
        if (i == pivotIdx) {
            cout << "*" << arr[i] << "*"; // Marks locked pivot position
        }
        else {
            cout << arr[i];
        }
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
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    cout << "  Partition(low=" << low << ", high=" << high << ") | pivot=" << pivot << ", initial i=" << i << "\n";

    for (int j = low; j <= high - 1; ++j) {
        ++g_pivotComparisons;
        if (arr[j] <= pivot) {
            ++i;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int pivotIdx = i + 1;
    int temp = arr[pivotIdx];
    arr[pivotIdx] = arr[high];
    arr[high] = temp;

    cout << "  -> Pivot " << pivot << " locked at index " << pivotIdx << " | Array: ";
    printArrayWithPivot(arr, g_totalN, pivotIdx);
    cout << "\n     Left range: [" << low << " .. " << (pivotIdx - 1) << "]"
        << ", Right range: [" << (pivotIdx + 1) << " .. " << high << "]\n";

    return pivotIdx;
}

// Required signature
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

void runQuickTest(const char* label, const int src[], int n) {
    int work[10];
    copyArray(src, work, n);
    g_pivotComparisons = 0;
    g_totalN = n;

    cout << "=== " << label << " ===\n";
    quickSort(work, 0, n - 1);
    cout << "Final sorted: ";
    printArrayWithPivot(work, n, -1);
    cout << " | Pivot comparisons: " << g_pivotComparisons << "\n\n";
}

int main() {
    int traceArr[] = { 6, 2, 4, 5, 3 };
    int incArr[] = { 1, 2, 3, 4, 5 };
    int decArr[] = { 5, 4, 3, 2, 1 };
    int eqArr[] = { 3, 3, 3, 3, 3 };

    runQuickTest("Task 4 Trace: {6, 2, 4, 5, 3}", traceArr, 5);
    runQuickTest("Task 4 Skewed Case 1: {1, 2, 3, 4, 5}", incArr, 5);
    runQuickTest("Task 4 Skewed Case 2: {5, 4, 3, 2, 1}", decArr, 5);
    runQuickTest("Task 4 All Equal: {3, 3, 3, 3, 3}", eqArr, 5);
    
    return 0;
}