#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter string: ";
    cin >> s;

    int maxLength = 0;

    for (int i = 0; i < s.length(); i++) {
        bool visited[256] = {false};
        int length = 0;

        for (int j = i; j < s.length(); j++) {
            if (visited[s[j]])
                break;

            visited[s[j]] = true;
            length++;
        }

        if (length > maxLength)
            maxLength = length;
    }

    cout << "Longest length = " << maxLength;

    return 0;
}