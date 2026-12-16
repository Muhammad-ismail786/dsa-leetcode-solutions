
#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    unordered_set<string> dict;
    vector<vector<string>> memo;
    vector<bool> visited;

    vector<string> solve(const string& s, int start) {
        if (start == s.size()) {
            return {""};
        }

        if (visited[start]) {
            return memo[start];
        }

        visited[start] = true;

        string word;

        for (int i = start; i < s.size(); i++) {
            word += s[i];

            if (dict.find(word) != dict.end()) {
                vector<string> suffixes = solve(s, i + 1);

                for (const string& suffix : suffixes) {
                    if (suffix.empty()) {
                        memo[start].push_back(word);
                    } else {
                        memo[start].push_back(word + " " + suffix);
                    }
                }
            }
        }

        return memo[start];
    }

public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        dict.clear();

        for (const string& word : wordDict) {
            dict.insert(word);
        }

        memo.assign(s.size(), {});
        visited.assign(s.size(), false);

        return solve(s, 0);
    }
};

int main() {
    Solution solution;

    string s = "catsanddog";

    vector<string> wordDict = {
        "cat", "cats", "and", "sand", "dog"
    };

    vector<string> result = solution.wordBreak(s, wordDict);

    cout << "Possible sentences:" << endl;

    for (const string& sentence : result) {
        cout << sentence << endl;
    }

    return 0;
}
