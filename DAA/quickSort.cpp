#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int swaps = 0;
int comparisons = 0;

// Deterministic partition (pivot = first element)
int partitionDet(vector<int> &arr, int low, int high) {
    int pivot = arr[low];
    int i = low, j = high;

    while (i < j) {
        while (arr[i] <= pivot && i <= high) { i++; comparisons++; }
        while (arr[j] > pivot && j >= low)  { j--; comparisons++; }
        if (i < j) {
            swap(arr[i], arr[j]);
            swaps++;
        }
    }
    swap(arr[low], arr[j]);
    swaps++;
    return j;
}

void quickDet(vector<int> &arr, int low, int high) {
    if (low < high) {
        int p = partitionDet(arr, low, high);
        quickDet(arr, low, p - 1);
        quickDet(arr, p + 1, high);
    }
}

// Randomized partition
int partitionRand(vector<int> &arr, int low, int high) {
    int r = low + rand() % (high - low + 1);
    swap(arr[low], arr[r]);
    swaps++;
    return partitionDet(arr, low, high);
}

void quickRand(vector<int> &arr, int low, int high) {
    if (low < high) {
        int p = partitionRand(arr, low, high);
        quickRand(arr, low, p - 1);
        quickRand(arr, p + 1, high);
    }
}

void print(vector<int> arr) {
    for (int x : arr) cout << x << " ";
    cout << endl;
}

int main() {
    srand(time(0));

    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> original(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> original[i];

    int ch;
    while (1) {
        vector<int> arr = original; // RESET array every time
        swaps = 0;
        comparisons = 0;

        cout << "\n1. Deterministic Quick Sort";
        cout << "\n2. Randomized Quick Sort";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> ch;

        if (ch == 1) {
            quickDet(arr, 0, n - 1);
            cout << "\nSorted (Deterministic): ";
            print(arr);
            cout << "Comparisons: " << comparisons << endl;
            cout << "Swaps: " << swaps << endl;
        }
        else if (ch == 2) {
            quickRand(arr, 0, n - 1);
            cout << "\nSorted (Randomized): ";
            print(arr);
            cout << "Comparisons: " << comparisons << endl;
            cout << "Swaps: " << swaps << endl;
        }
        else if (ch == 3) {
            cout << "Exiting...";
            break;
        }
        else {
            cout << "Invalid choice!";
        }
    }
}
