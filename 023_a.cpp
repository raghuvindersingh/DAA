#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int arr[] = {42, 32, 33, 52, 37, 47, 51};
    int n = 7;

    vector<int> bucket[10];

    for (int i = 0; i < n; i++) {
        int index = arr[i] / 10;
        bucket[index].push_back(arr[i]);
    }

    for (int i = 0; i < 10; i++) {
        sort(bucket[i].begin(), bucket[i].end());
    }

    cout << "Sorted array: ";

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < bucket[i].size(); j++) {
            cout << bucket[i][j] << " ";
        }
    }

    return 0;
}