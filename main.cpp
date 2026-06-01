#include <iostream>
#include <vector>
#include <chrono>
#include <random>

using namespace std;

// Struktura rikiavimo statistikai saugoti
struct SortStats {
    long long comparisons = 0;
    long long swaps = 0;
};

// ---------------------------
// INSERTION SORT
// ---------------------------
void insertionSort(vector<int>& arr, SortStats& stats) {
    int n = arr.size();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            stats.comparisons++;

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                stats.swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

// ---------------------------
// MERGE FUNKCIJA
// ---------------------------
void mergeArrays(vector<int>& arr, int left, int mid, int right, SortStats& stats) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        stats.comparisons++;

        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

// ---------------------------
// MERGE SORT
// ---------------------------
void mergeSort(vector<int>& arr, int left, int right, SortStats& stats) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid, stats);
    mergeSort(arr, mid + 1, right, stats);

    mergeArrays(arr, left, mid, right, stats);
}

// ---------------------------
// PAGALBINĖS FUNKCIJOS
// ---------------------------
void generateRandom(vector<int>& arr, int n, mt19937& gen, uniform_int_distribution<int>& dist) {
    arr.resize(n);
    for (int i = 0; i < n; i++) arr[i] = dist(gen);
}

void generateReverse(vector<int>& arr, int n) {
    arr.resize(n);
    for (int i = 0; i < n; i++) arr[i] = n - i;
}

void generateSorted(vector<int>& arr, int n) {
    arr.resize(n);
    for (int i = 0; i < n; i++) arr[i] = i;
}

// ---------------------------
// PAGRINDINĖ PROGRAMA
// ---------------------------
int main() {
    vector<int> sizes = {5000, 10000, 50000};

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 100000);

    for (int n : sizes) {
        cout << "\n=============================\n";
        cout << "ELEMENTU KIEKIS: " << n << "\n";
        cout << "=============================\n";

        vector<int> original(n);

        // -------------------------------------
        // 1) NESURIKIUOTI DUOMENYS
        // -------------------------------------
        generateRandom(original, n, gen, dist);
        cout << "\n--- Nesurikiuoti duomenys ---\n";

        // Insertion sort
        long long totalIns = 0, totalInsComp = 0, totalInsSwap = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            insertionSort(arr, stats);
            auto end = chrono::high_resolution_clock::now();

            totalIns += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalInsComp += stats.comparisons;
            totalInsSwap += stats.swaps;
        }

        cout << "Insertion sort (vidurkis): " << totalIns / 5 << " us\n";
        cout << "Palyginimai: " << totalInsComp / 5 << "\n";
        cout << "Sukeitimai: " << totalInsSwap / 5 << "\n";

        // Merge sort
        long long totalMer = 0, totalMerComp = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            mergeSort(arr, 0, arr.size() - 1, stats);
            auto end = chrono::high_resolution_clock::now();

            totalMer += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalMerComp += stats.comparisons;
        }

        cout << "Merge sort (vidurkis): " << totalMer / 5 << " us\n";
        cout << "Palyginimai: " << totalMerComp / 5 << "\n";
        cout << "Sukeitimai: 0 (nenaudojami)\n";


        // -------------------------------------
        // 2) ATVIRKŠČIAI SURIKIUOTI
        // -------------------------------------
        generateReverse(original, n);
        cout << "\n--- Atvirkščiai surikiuoti duomenys ---\n";

        totalIns = totalInsComp = totalInsSwap = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            insertionSort(arr, stats);
            auto end = chrono::high_resolution_clock::now();

            totalIns += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalInsComp += stats.comparisons;
            totalInsSwap += stats.swaps;
        }

        cout << "Insertion sort (vidurkis): " << totalIns / 5 << " us\n";
        cout << "Palyginimai: " << totalInsComp / 5 << "\n";
        cout << "Sukeitimai: " << totalInsSwap / 5 << "\n";

        totalMer = totalMerComp = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            mergeSort(arr, 0, arr.size() - 1, stats);
            auto end = chrono::high_resolution_clock::now();

            totalMer += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalMerComp += stats.comparisons;
        }

        cout << "Merge sort (vidurkis): " << totalMer / 5 << " us\n";
        cout << "Palyginimai: " << totalMerComp / 5 << "\n";


        // -------------------------------------
        // 3) JAU SURIKIUOTI
        // -------------------------------------
        generateSorted(original, n);
        cout << "\n--- Jau surikiuoti duomenys ---\n";

        totalIns = totalInsComp = totalInsSwap = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            insertionSort(arr, stats);
            auto end = chrono::high_resolution_clock::now();

            totalIns += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalInsComp += stats.comparisons;
            totalInsSwap += stats.swaps;
        }

        cout << "Insertion sort (vidurkis): " << totalIns / 5 << " us\n";
        cout << "Palyginimai: " << totalInsComp / 5 << "\n";
        cout << "Sukeitimai: " << totalInsSwap / 5 << "\n";

        totalMer = totalMerComp = 0;

        for (int k = 0; k < 5; k++) {
            vector<int> arr = original;
            SortStats stats;

            auto start = chrono::high_resolution_clock::now();
            mergeSort(arr, 0, arr.size() - 1, stats);
            auto end = chrono::high_resolution_clock::now();

            totalMer += chrono::duration_cast<chrono::microseconds>(end - start).count();
            totalMerComp += stats.comparisons;
        }

        cout << "Merge sort (vidurkis): " << totalMer / 5 << " us\n";
        cout << "Palyginimai: " << totalMerComp / 5 << "\n";
    }

    return 0;
}
