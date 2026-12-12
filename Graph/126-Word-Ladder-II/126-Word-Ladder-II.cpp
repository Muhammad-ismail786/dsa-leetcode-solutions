
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    unordered_map<string, vector<string>> parents;
    vector<vector<string>> ans;

    void dfs(string word, string beginWord, vector<string>& path) {
        if (word == beginWord) {
            vector<string> temp = path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for (const string& parent : parents[word]) {
            path.push_back(parent);
            dfs(parent, beginWord, path);
            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(
        string beginWord,
        string endWord,
        vector<string>& wordList
    ) {
        parents.clear();
        ans.clear();

        unordered_set<string> dict(wordList.begin(), wordList.end());

        if (!dict.count(endWord)) {
            return {};
        }

        queue<string> q;
        q.push(beginWord);

        unordered_set<string> visited;
        visited.insert(beginWord);

        bool found = false;

        while (!q.empty() && !found) {
            int n = q.size();
            unordered_set<string> levelVisited;

            while (n--) {
                string current = q.front();
                q.pop();

                for (int i = 0; i < current.size(); i++) {
                    string next = current;

                    for (char c = 'a'; c <= 'z'; c++) {
                        if (c == current[i]) {
                            continue;
                        }

                        next[i] = c;

                        if (dict.count(next) && !visited.count(next)) {
                            parents[next].push_back(current);

                            if (levelVisited.insert(next).second) {
                                if (next == endWord) {
                                    found = true;
                                } else {
                                    q.push(next);
                                }
                            }
                        }
                    }
                }
            }

            for (const string& word : levelVisited) {
                visited.insert(word);
            }
        }

        if (found) {
            vector<string> path = {endWord};
            dfs(endWord, beginWord, path);
        }

        return ans;
    }
};

int main() {
    Solution solution;

    string beginWord = "hit";
    string endWord = "cog";

    vector<string> wordList = {
        "hot", "dot", "dog", "lot", "log", "cog"
    };

    vector<vector<string>> result =
        solution.findLadders(beginWord, endWord, wordList);

    for (const auto& path : result) {
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];

            if (i != path.size() - 1) {
                cout << " -> ";
            }
        }

        cout << endl;
    }

    return 0;
}
