
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    unordered_map<string, bool> memo;

    bool solve(string s1, string s2) {

        if (s1 == s2) {
            return true;
        }

        string a = s1;
        string b = s2;

        sort(a.begin(), a.end());
        sort(b.begin(), b.end());

        if (a != b) {
            return false;
        }

        string key = s1 + "#" + s2;

        if (memo.find(key) != memo.end()) {
            return memo[key];
        }

        int n = s1.length();

        for (int i = 1; i < n; i++) {

            // Without swapping
            bool withoutSwap =
                solve(s1.substr(0, i), s2.substr(0, i)) &&
                solve(s1.substr(i), s2.substr(i));

            if (withoutSwap) {
                return memo[key] = true;
            }

            // With swapping
            bool withSwap =
                solve(s1.substr(0, i), s2.substr(n - i)) &&
                solve(s1.substr(i), s2.substr(0, n - i));

            if (withSwap) {
                return memo[key] = true;
            }
        }

        return memo[key] = false;
    }

    bool isScramble(string s1, string s2) {
        return solve(s1, s2);
    }
};

int main() {

    Solution sol;

    string s1 = "great";
    string s2 = "rgeat";

    cout << boolalpha;
    cout << sol.isScramble(s1, s2) << endl;

    return 0;
}
