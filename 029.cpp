#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string s, int left, int right) {

    while (left < right) {

        if (s[left] != s[right])
            return false;

        left++;
        right--;
    }

    return true;
}

int main() {
    string s;
    cout << "Enter string: ";
    cin >> s;

    string longest = "";

    for (int i = 0; i < s.length(); i++) {

        for (int j = i; j < s.length(); j++) {

            if (isPalindrome(s, i, j)) {

                if (j - i + 1 > longest.length()) {
                    longest = s.substr(i, j - i + 1);
                }
            }
        }
    }

    cout << "Longest palindrome = " << longest;

    return 0;
}