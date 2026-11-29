#include <iostream>
using namespace std;

int main() {
    int arr[] = {1, 2, 3, 1};
    int n = 4;

    int low = 0;
    int high = n - 1;

    while (low < high) {

        int mid = (low + high) / 2;

        if (arr[mid] > arr[mid + 1])
            high = mid;
        else
            low = mid + 1;
    }

    cout << "Peak index = " << low;
    cout << "\nPeak element = " << arr[low];

    return 0;
}