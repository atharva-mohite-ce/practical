#include <iostream>
#include <vector>
#include <omp.h>
#include <cstdlib>

using namespace std;

void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        temp[k++] = (arr[i] < arr[j]) ? arr[i++] : arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (int idx = left; idx <= right; idx++) arr[idx] = temp[idx - left];
}

void parallelMergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section // Thread 1 sorts the left half
            parallelMergeSort(arr, left, mid);

            #pragma omp section // Thread 2 sorts the right half
            parallelMergeSort(arr, mid + 1, right);
        }
        merge(arr, left, mid, right); // Main thread merges them
    }
}

int main() {
    int n = 10000; 
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = rand() % 1000;

    double start = omp_get_wtime();
    parallelMergeSort(arr, 0, n - 1);
    double end = omp_get_wtime();

    cout << "Parallel Merge Sort completed in " << (end - start) << " seconds.\n";
    return 0;
}
