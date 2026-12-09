
# 115. Distinct Subsequences

## Intuition

We are given two strings, `s` and `t`.

We need to count how many distinct subsequences of `s` are equal to `t`.

A subsequence is formed by deleting zero or more characters without changing the relative order of the remaining characters.

We can solve this problem using Dynamic Programming.

We use a 2D DP table to store the number of ways to form different prefixes of `t` using prefixes of `s`.

## Approach

1. Let `m` be the length of `s` and `n` be the length of `t`.

2. Create a 2D DP array:

   `dp[i][j]` represents the number of ways to form the first `j` characters of `t` using the first `i` characters of `s`.

3. Initialize the first column:

   `dp[i][0] = 1`, because an empty string can always be formed in exactly one way.

4. Traverse both strings using nested loops.

5. If the current characters do not match:
   - We can only skip the current character of `s`.
   - `dp[i][j] = dp[i-1][j]`

6. If the current characters match:
   - We can skip the current character of `s`.
   - Or use it to match the current character of `t`.
   - `dp[i][j] = dp[i-1][j] + dp[i-1][j-1]`

7. Finally, return `dp[m][n]`.

## Complexity

- Time complexity:
  $$O(m \times n)$$

  We visit every cell of the DP table once.

- Space complexity:
  $$O(m \times n)$$

  We use a 2D DP table of size `(m + 1) * (n + 1)`.

## Code

```cpp
class Solution {
public:
    int numDistinct(string s, string t) {
        int m = s.size();
        int n = t.size();

        vector<vector<unsigned long long>> dp(
            m + 1,
            vector<unsigned long long>(n + 1, 0)
        );

        for (int i = 0; i <= m; i++) {
            dp[i][0] = 1;
        }

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {

                dp[i][j] = dp[i - 1][j];

                if (s[i - 1] == t[j - 1]) {
                    dp[i][j] += dp[i - 1][j - 1];
                }
            }
        }

        return dp[m][n];
    }
};
```
