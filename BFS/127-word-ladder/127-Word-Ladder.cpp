
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
using namespace std;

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

int main() {
    string beginWord = "hit";
    string endWord = "cog";

    vector<string> wordList = {
        "hot", "dot", "dog", "lot", "log", "cog"
    };

    cout << "Shortest Transformation Length: "
         << ladderLength(beginWord, endWord, wordList)
         << endl;

    return 0;
}
