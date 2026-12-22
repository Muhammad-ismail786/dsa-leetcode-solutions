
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

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                dfs(board, r, c, &root, result);
            }
        }

        return result;
    }
};
