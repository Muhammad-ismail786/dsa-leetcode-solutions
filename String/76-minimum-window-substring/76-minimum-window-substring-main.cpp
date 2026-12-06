
#include <iostream>
#include <vector>
#include <string>
#include <climits>
using namespace std;

string minWindow(string s, string t) {
    if (s.size() < t.size()) {
        return "";
    }

    vector<int> freq(128, 0);

    for (char c : t) {
        freq[c]++;
    }

    int left = 0;
    int required = t.size();

    int minLength = INT_MAX;
    int start = 0;

    for (int right = 0; right < s.size(); right++) {

        if (freq[s[right]] > 0) {
            required--;
        }

        freq[s[right]]--;

        while (required == 0) {
            int windowLength = right - left + 1;

            if (windowLength < minLength) {
                minLength = windowLength;
                start = left;
            }

            freq[s[left]]++;

            if (freq[s[left]] > 0) {
                required++;
            }

            left++;
        }
    }

    if (minLength == INT_MAX) {
        return "";
    }

    return s.substr(start, minLength);
}

int main() {
    string s = "ADOBECODEBANC";
    string t = "ABC";

    cout << "Minimum Window: " << minWindow(s, t) << endl;

    return 0;
}
