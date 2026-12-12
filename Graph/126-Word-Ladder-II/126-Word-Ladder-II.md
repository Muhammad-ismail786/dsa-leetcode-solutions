
# Intuition

We need to find all shortest transformation sequences from `beginWord` to `endWord`.

Each transformation can change only one character, and the resulting word must exist in `wordList`.

We use BFS to find the shortest paths because BFS explores words level by level.

To find all shortest paths, we store all possible parents of each word in a map. After BFS, we use DFS with backtracking to generate all shortest transformation sequences.

# Approach

1. Convert `wordList` into an `unordered_set` for fast lookup.
2. Check whether `endWord` exists in the dictionary.
3. Start BFS using a queue, beginning with `beginWord`.
4. Generate neighboring words by changing one character at a time from `'a'` to `'z'`.
5. Store every valid parent using `parents[next].push_back(current)`.
6. Use `levelVisited` to ensure each word is added to the queue only once per level while preserving all possible parents.
7. Mark words as visited after processing the entire current level.
8. Stop BFS after completely processing the level in which `endWord` is found.
9. Use DFS and backtracking to generate all shortest paths.
10. Reverse each path and store it in the final answer.

# Complexity

- Time complexity:
  - BFS: `O(N * 26 * L^2)`
  - DFS: `O(P * D * L)`
  - Total: `O(N * 26 * L^2 + P * D * L)`

- Space complexity:
  - Auxiliary space: `O(E + N * L + D)`
  - Output space: `O(P * D * L)`

Where:
- `N` = Number of words in the dictionary.
- `L` = Length of each word.
- `E` = Number of parent relationships.
- `P` = Number of shortest transformation sequences.
- `D` = Length of a shortest transformation sequence.

# Code

```cpp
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
```
