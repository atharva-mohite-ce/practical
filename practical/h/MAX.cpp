#include <iostream>
#include <vector>
#include <climits>
#include <omp.h>
#include <cstdlib>

using namespace std;

int main() {
    int n = 10000;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = rand() % 1000; 

    int min_val = INT_MAX;
    int max_val = INT_MIN;
    long long sum = 0; // Prevent integer overflow

    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for (int i = 0; i < n; i++) {
        if (arr[i] < min_val) min_val = arr[i];
        if (arr[i] > max_val) max_val = arr[i];
        sum += arr[i];
    }

    double avg = (double)sum / n;

    cout << "Array Size: " << n << endl;
    cout << "Min: " << min_val << "\nMax: " << max_val << "\nSum: " << sum << "\nAvg: " << avg << endl;

    return 0;
}
