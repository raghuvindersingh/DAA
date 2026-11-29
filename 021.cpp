#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int arr[] = {7, 4, 6, 3, 9, 1};
    int n = 6;
    int k = 2;

    sort(arr, arr + n);

    cout << "Kth largest = " << arr[n - k];

    return 0;
}