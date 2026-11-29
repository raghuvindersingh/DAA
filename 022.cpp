#include <iostream>
using namespace std;

int main() {
    int arr[] = {1, 0, 2, 0, 4, 0, 5};
    int n = 7;

    for (int i = 0; i < n; i++) {

        if (arr[i] == 0) {

            for (int j = i; j < n - 1; j++)
                arr[j] = arr[j + 1];

            arr[n - 1] = 0;
        }
    }

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}