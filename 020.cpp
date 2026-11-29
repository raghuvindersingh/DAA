#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter string: ";
    cin >> s;

    string longest = "";

    for (int i = 0; i < s.length(); i++) {

        bool visited[256] = {false};
        string current = "";

        for (int j = i; j < s.length(); j++) {

            if (visited[s[j]])
                break;

            visited[s[j]] = true;
            current += s[j];
        }

        if (current.length() > longest.length())
            longest = current;
    }

    cout << "Longest substring = " << longest;

    return 0;
}