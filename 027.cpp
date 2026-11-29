#include <iostream>
using namespace std;

int main() {
    int parking[3][4] = {
        {1, 1, 0, 1},
        {1, 0, 1, 0},
        {0, 1, 1, 1}
    };

    bool parked = false;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 4; j++) {

            if (parking[i][j] == 0) {

                parking[i][j] = 1;

                cout << "Car parked at row "
                     << i << ", column " << j;

                parked = true;
                break;
            }
        }

        if (parked)
            break;
    }

    if (!parked)
        cout << "Parking is full";

    return 0;
}