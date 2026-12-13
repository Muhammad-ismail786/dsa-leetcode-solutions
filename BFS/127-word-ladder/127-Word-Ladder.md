# LeetCode 127: Word Ladder

## Intuition

We need to find the shortest transformation sequence from `beginWord` to `endWord`.

We can use **Breadth-First Search (BFS)** because BFS explores all possible transformations level by level and guarantees the shortest path in an unweighted graph.

Each word represents a node, and two words are connected if they differ by exactly one character.

## Approach

1. Store all dictionary words in an `unordered_set` for fast lookup.
2. Check if `endWord` exists in the dictionary. If not, return `0`.
3. Initialize a queue with `beginWord` and step count `1`.
4. Use a `visited` set to avoid processing the same word multiple times.
5. For each word:
   - Change each character from `'a'` to `'z'`.
   - Check whether the new word exists in the dictionary and has not been visited.
   - If valid, add it to the queue with `steps + 1`.
6. If the current word equals `endWord`, return the number of steps.
7. If no transformation is possible, return `0`.

## Complexity

- Time complexity: \(O(N \times L \times 26)\)

- Space complexity: \(O(N \times L)\)

Where:
- `N` = Number of words in `wordList`.
- `L` = Length of each word.

## Code

```cpp
class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> words(wordList.begin(), wordList.end());

        if (words.find(endWord) == words.end()) {
            return 0;
        }

        queue<pair<string, int>> q;
        q.push({beginWord, 1});

        unordered_set<string> visited;
        visited.insert(beginWord);

        while (!q.empty()) {
            auto [word, steps] = q.front();
            q.pop();

            if (word == endWord) {
                return steps;
            }

            for (int i = 0; i < word.size(); i++) {
                char original = word[i];

                for (char ch = 'a'; ch <= 'z'; ch++) {
                    word[i] = ch;

                    if (words.count(word) && !visited.count(word)) {
                        visited.insert(word);
                        q.push({word, steps + 1});
                    }
                }

                word[i] = original;
            }
        }

        return 0;
    }
};
```
