#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <chrono>

using namespace std;

void bitonicMerge(vector<int> &arr, int low, int cnt, bool dir) {
    if (cnt > 1) {
        int k = cnt / 2;
        for (int i = low; i < low + k; i++) {
            if (dir == (arr[i] > arr[i + k])) swap(arr[i], arr[i + k]);
        }
        bitonicMerge(arr, low, k, dir);
        bitonicMerge(arr, low + k, k, dir);
    }
}

void bitonicSort(vector<int> &arr, int low, int cnt, bool dir) {
    if (cnt > 1) {
        int k = cnt / 2;
        bitonicSort(arr, low, k, true);
        bitonicSort(arr, low + k, k, false);
        bitonicMerge(arr, low, cnt, dir);
    }
}

vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) arr[i] = rand() % 10000;
    return arr;
}

void printArray(const vector<int> &arr) {
    for (int i = 0; i < arr.size(); i++) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    srand(time(0));

    vector<int> sizes = {1024, 32768, 1048576};

    for (int sz : sizes) {
        cout << "\n=== Array size: " << sz << " ===\n";
        double totalTime = 0;
        for (int t = 1; t <= 10; t++) {
            vector<int> arr = generateRandomArray(sz);
            auto start = chrono::high_resolution_clock::now();
            bitonicSort(arr, 0, arr.size(), true);
            auto end = chrono::high_resolution_clock::now();
            chrono::duration<double> elapsed = end - start;
            totalTime += elapsed.count();
            cout << "Run " << t << ": " << elapsed.count() << " seconds\n";
        }
        cout << "Average execution time over 10 runs: " << totalTime / 10 << " seconds\n";
    }

    vector<int> demo(8);
    cout << "\n=== Demo: Enter 8 numbers ===\n";
    for (int i = 0; i < 8; i++) cin >> demo[i];

    cout << "Before sorting: ";
    printArray(demo);

    bitonicSort(demo, 0, demo.size(), true);

    cout << "After sorting:  ";
    printArray(demo);

    return 0;
}
