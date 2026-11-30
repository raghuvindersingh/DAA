#include <iostream>
using namespace std;

int main() {
    int arr[] = {3, 1, 2, 4, 7, 6, 5};
    int n = 7;

    int left = 0;
    int right = n - 1;

    while (left < right) {

        if (arr[left] % 2 == 0) {
            left++;
        }
        else if (arr[right] % 2 != 0) {
            right--;
        }
        else {
            swap(arr[left], arr[right]);
            left++;
            right--;
        }
    }

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}