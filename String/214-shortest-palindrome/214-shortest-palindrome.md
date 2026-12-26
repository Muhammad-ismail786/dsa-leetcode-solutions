
# 214. Shortest Palindrome | KMP Algorithm | C++

## Intuition

The goal is to convert the given string into the shortest possible palindrome by adding characters only at the beginning.

Instead of checking every possible prefix, we can use the KMP (Knuth-Morris-Pratt) algorithm to efficiently find the longest palindromic prefix.

By reversing the original string and combining it with the original string using a separator (`#`), we can calculate the LPS (Longest Prefix Suffix) array.

The last value of the LPS array gives us the length of the longest palindromic prefix.

We can then reverse the remaining characters and prepend them to the original string to obtain the shortest palindrome.

## Approach

1. Create a reversed copy of the original string.
2. Build a combined string using `s + "#" + reverse(s)`.
3. Calculate the LPS array using the KMP algorithm.
4. Get the longest palindromic prefix length from the last element of the LPS array.
5. Extract the remaining characters that are not part of the palindromic prefix.
6. Reverse the remaining characters.
7. Prepend them to the original string and return the result.

## Complexity

- **Time complexity:** O(n) — Reversing the string, constructing the LPS array, and building the result all take linear time.
- **Space complexity:** O(n) — The combined string and LPS array require linear extra space.

## Code

```cpp
class Solution {
public:
    string shortestPalindrome(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());

        string combined = s + "#" + rev;

        vector<int> lps(combined.size(), 0);

        int len = 0;

        for (int i = 1; i < combined.size();) {
            if (combined[i] == combined[len]) {
                len++;
                lps[i] = len;
                i++;
            }
            else {
                if (len != 0) {
                    len = lps[len - 1];
                }
                else {
                    lps[i] = 0;
                    i++;
                }
            }
        }

        int longestPalindrome = lps.back();

        string remaining = s.substr(longestPalindrome);
        reverse(remaining.begin(), remaining.end());

        return remaining + s;
    }
};
```
