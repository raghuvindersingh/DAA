#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Enter number: ";
    cin >> n;

    int low = 0;
    int high = n;
    int answer = 0;

    while (low <= high) {

        long long mid = (low + high) / 2;

        if (mid * mid <= n) {
            answer = mid;
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    cout << "Square root = " << answer;

    return 0;
}