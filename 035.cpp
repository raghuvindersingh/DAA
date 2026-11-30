#include <iostream>
#include <climits>
using namespace std;

int main() {
    int arr[] = {2, 2, 3, 1};
    int n = 4;

    long long first = LLONG_MIN;
    long long second = LLONG_MIN;
    long long third = LLONG_MIN;

    for (int i = 0; i < n; i++) {

        int num = arr[i];

        // Ignore duplicates
        if (num == first ||
            num == second ||
            num == third)
            continue;

        if (num > first) {

            third = second;
            second = first;
            first = num;
        }

        else if (num > second) {

            third = second;
            second = num;
        }

        else if (num > third) {

            third = num;
        }
    }

    if (third == LLONG_MIN)
        cout << "Third maximum does not exist";
    else
        cout << "Third maximum = " << third;

    return 0;
}