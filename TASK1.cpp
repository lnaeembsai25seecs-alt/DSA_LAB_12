#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

struct SortStats {
    long long comparisons = 0; // Data-value comparisons only
    long long swaps = 0;       // Swaps (Bubble, Selection, Quick)
    long long shifts = 0;      // Right shifts (Insertion only)
};

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; ++i) {
        dest[i] = src[i];
    }
}

bool isSortedAscending(const int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

bool sameFrequencies(const int orig[], const int sorted[], int n) {
    bool used[20] = { false };
    for (int i = 0; i < n; ++i) {
        bool found = false;
        for (int j = 0; j < n; ++j) {
            if (!used[j] && orig[i] == sorted[j]) {
                used[j] = true;
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

void bubbleSort(int arr[], int n, SortStats& st) {
    for (int pass = 0; pass < n - 1; ++pass) {
        for (int j = 0; j < n - 1 - pass; ++j) {
            ++st.comparisons;
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                ++st.swaps;
            }
        }
    }
}

void bubbleSortOptimized(int arr[], int n, SortStats& st) {
    for (int pass = 0; pass < n - 1; ++pass) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; ++j) {
            ++st.comparisons;
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
                ++st.swaps;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(int arr[], int n, SortStats& st) {
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j) {
            ++st.comparisons;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            int tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
            ++st.swaps;
        }
    }
}

void insertionSort(int arr[], int n, SortStats& st) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            ++st.comparisons; // Counts both shifting checks and the stopping check
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                ++st.shifts;
                --j;
            }
            else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

int partition(int arr[], int low, int high, SortStats& st) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; ++j) {
        ++st.comparisons;
        if (arr[j] <= pivot) {
            ++i;
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            ++st.swaps;
        }
    }
    int p = i + 1;
    int tmp = arr[p];
    arr[p] = arr[high];
    arr[high] = tmp;
    ++st.swaps;
    return p;
}

void quickSort(int arr[], int low, int high, SortStats& st) {
    if (low < high) {
        int p = partition(arr, low, high, st);
        quickSort(arr, low, p - 1, st);
        quickSort(arr, p + 1, high, st);
    }
}

int main() {
    struct TestCase {
        const char* label;
        int values[10];
        int n;
    };

    TestCase tests[] = {
        {"Mixed order",           {6, 2, 4, 5, 1},   5},
        {"Already sorted",        {1, 2, 4, 5, 6},   5},
        {"Reverse sorted",        {6, 5, 4, 2, 1},   5},
        {"Repeated & negative",   {4, -1, 4, 2, -1}, 5},
        {"Single element",        {7},               1},
        {"Empty array (n = 0)",   {0},               0}
    };

    cout << left << setw(22) << "Test Case"
        << setw(14) << "Bubble(C/Sw)"
        << setw(14) << "OptBub(C/Sw)"
        << setw(14) << "Select(C/Sw)"
        << setw(14) << "Insert(C/Sh)"
        << setw(14) << "Quick(C/Sw)"
        << "Verified\n";
    cout << string(100, '-') << "\n";

    for (const auto& tc : tests) {
        // Valid allocated array even when tc.n == 0 (never zero-length C++ array)
        int* buf = new int[tc.n > 0 ? tc.n : 1];
        bool ok = true;

        SortStats sBub, sOpt, sSel, sIns, sQck;

        copyArray(tc.values, buf, tc.n);
        bubbleSort(buf, tc.n, sBub);
        ok &= isSortedAscending(buf, tc.n) && sameFrequencies(tc.values, buf, tc.n);

        copyArray(tc.values, buf, tc.n);
        bubbleSortOptimized(buf, tc.n, sOpt);
        ok &= isSortedAscending(buf, tc.n) && sameFrequencies(tc.values, buf, tc.n);

        copyArray(tc.values, buf, tc.n);
        selectionSort(buf, tc.n, sSel);
        ok &= isSortedAscending(buf, tc.n) && sameFrequencies(tc.values, buf, tc.n);

        copyArray(tc.values, buf, tc.n);
        insertionSort(buf, tc.n, sIns);
        ok &= isSortedAscending(buf, tc.n) && sameFrequencies(tc.values, buf, tc.n);

        copyArray(tc.values, buf, tc.n);
        quickSort(buf, 0, tc.n - 1, sQck); // For n=0: low=0, high=-1 -> immediate return
        ok &= isSortedAscending(buf, tc.n) && sameFrequencies(tc.values, buf, tc.n);

        cout << left << setw(22) << tc.label
            << setw(14) << (to_string(sBub.comparisons) + "/" + to_string(sBub.swaps))
            << setw(14) << (to_string(sOpt.comparisons) + "/" + to_string(sOpt.swaps))
            << setw(14) << (to_string(sSel.comparisons) + "/" + to_string(sSel.swaps))
            << setw(14) << (to_string(sIns.comparisons) + "/" + to_string(sIns.shifts))
            << setw(14) << (to_string(sQck.comparisons) + "/" + to_string(sQck.swaps))
            << (ok ? "PASS" : "FAIL") << "\n";

        delete[] buf;
    }

    return 0;
}