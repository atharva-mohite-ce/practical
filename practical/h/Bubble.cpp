#include <iostream>
#include <vector>
#include <omp.h>
#include <cstdlib> // For rand()

using namespace std;

void parallelBubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        int first = i % 2; // Alternates starting index: 0 (Even) or 1 (Odd)
        
        #pragma omp parallel for
        for (int j = first; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int main() {
    int n = 10000; // Large array to actually show parallel speed
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = rand() % 1000;

    double start = omp_get_wtime();
    parallelBubbleSort(arr);
    double end = omp_get_wtime();

    cout << "Parallel Bubble Sort completed in " << (end - start) << " seconds.\n";
    return 0;
}
