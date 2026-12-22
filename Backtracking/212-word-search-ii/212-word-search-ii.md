
# 212. Word Search II | Trie-Based DFS with Backtracking

## Intuition

Searching for every word independently would repeat many operations on the board.

Instead, we can store all words in a Trie and search the board using DFS.

The Trie allows us to stop exploring a path immediately when its characters do not match any word prefix.

This makes the solution more efficient, especially when searching for many words.

## Approach

1. Build a Trie containing all the given words.
2. Start DFS from every cell in the board.
3. Check whether the current character exists in the corresponding Trie node.
4. If the character does not exist, stop exploring that path.
5. If a complete word is found, add it to the result and clear the stored word to prevent duplicates.
6. Mark the current board cell as visited using `'#'`.
7. Explore all four neighboring directions:
   - Up
   - Down
   - Left
   - Right
8. Restore the original character using backtracking.

## Complexity

- Time complexity:

  `O(S + m * n * 4 * 3^(L-1))`

  Building the Trie takes `O(S)`, where `S` is the total number of characters in all words.

  DFS explores possible paths from every board cell. After the first move, at most three directions remain because the previous cell cannot be revisited.

- Space complexity:

  `O(S + L + K)`

  `O(S)` for the Trie, `O(L)` for the recursion stack, and `O(K)` for the returned words, where `K` is the total number of characters in the result.

## Code

```cpp
class TrieNode {
public:
    TrieNode* children[26]{};
    string word = "";
};

class Solution {
private:
    void dfs(vector<vector<char>>& board, int r, int c,
             TrieNode* node, vector<string>& result) {

        char ch = board[r][c];

        if (ch == '#') return;

        TrieNode* child = node->children[ch - 'a'];

        if (!child) return;

        board[r][c] = '#';

        if (!child->word.empty()) {
            result.push_back(child->word);
            child->word = "";
        }

        int m = board.size();
        int n = board[0].size();

        if (r > 0) dfs(board, r - 1, c, child, result);
        if (r + 1 < m) dfs(board, r + 1, c, child, result);
        if (c > 0) dfs(board, r, c - 1, child, result);
        if (c + 1 < n) dfs(board, r, c + 1, child, result);

        board[r][c] = ch;
    }

public:
    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {

        TrieNode root;

        // Build Trie
        for (const string& word : words) {
            TrieNode* node = &root;

            for (char ch : word) {
                int index = ch - 'a';

                if (!node->children[index]) {
                    node->children[index] = new TrieNode();
                }

                node = node->children[index];
            }

            node->word = word;
        }

        vector<string> result;

        int m = board.size();
        int n = board[0].size();

        // DFS from every cell
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                dfs(board, r, c, &root, result);
            }
        }

        return result;
    }
};
```
