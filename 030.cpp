#include <iostream>
using namespace std;

int main() {
    int arr[] = {3, 4, -1, 1};
    int n = 4;

    for (int number = 1; number <= n + 1; number++) {

        bool found = false;

        for (int i = 0; i < n; i++) {

            if (arr[i] == number) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "First missing positive = " << number;
            break;
        }
    }

    return 0;
}