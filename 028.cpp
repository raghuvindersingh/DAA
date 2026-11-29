#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Enter number of stairs: ";
    cin >> n;

    if (n <= 2) {
        cout << "Number of ways = " << n;
        return 0;
    }

    int first = 1;
    int second = 2;
    int current;

    for (int i = 3; i <= n; i++) {

        current = first + second;

        first = second;
        second = current;
    }

    cout << "Number of ways = " << second;

    return 0;
}