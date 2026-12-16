
# 140. Word Break II | Backtracking + Memoization | Top-Down Dynamic Programming | C++

## Intuition

We need to find all possible sentences that can be created by splitting the given string into valid dictionary words.

At every position, we try different prefixes of the string.

If a prefix exists in the dictionary, we recursively solve the remaining part of the string.

We use memoization to store previously calculated results so that we do not solve the same substring repeatedly.

## Approach

1. Store all dictionary words in an `unordered_set` for fast lookup.
2. Use a recursive function `solve(s, start)` to generate all valid sentences starting from index `start`.
3. Build a word character by character.
4. Whenever the current word exists in the dictionary:
   - Recursively solve the remaining substring.
   - Combine the current word with every valid suffix.
5. Store the generated sentences in `memo[start]`.
6. Use a `visited` array to distinguish between an uncomputed position and a position that has already been computed, even if it has no valid sentences.
7. Return all sentences generated from index `0`.

## Complexity

- Time complexity: Output-sensitive and can be exponential in the length of the string because the number of valid sentences can be exponential.
- Space complexity: O(n) auxiliary recursion and memoization states, excluding the memory required to store the generated sentences. The output itself can also be exponential.

## Code

```cpp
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
```
