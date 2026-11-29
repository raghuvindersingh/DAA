#include <iostream>
using namespace std;

int main() {
    int arr[] = {3, 1, 3, 2, 1, 4, 3};
    int n = 7;

    for (int i = 0; i < n; i++) {

        for (int j = i + 1; j < n; j++) {

            if (arr[i] == arr[j]) {

                for (int k = j; k < n - 1; k++) {
                    arr[k] = arr[k + 1];
                }

                n--;
                j--;
            }
        }
    }

    cout << "Array after removing duplicates:\n";

    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    return 0;
}