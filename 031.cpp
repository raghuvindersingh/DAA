#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string s = "cbaebabacd";
    string pattern = "abc";

    string sortedPattern = pattern;
    sort(sortedPattern.begin(), sortedPattern.end());

    for (int i = 0; i <= s.length() - pattern.length(); i++) {

        string part = s.substr(i, pattern.length());

        sort(part.begin(), part.end());

        if (part == sortedPattern)
            cout << i << " ";
    }

    return 0;
}