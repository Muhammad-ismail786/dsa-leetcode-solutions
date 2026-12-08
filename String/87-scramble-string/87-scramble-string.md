# 87. Scramble String

**Difficulty:** Hard

**Topics:** String, Recursion, Dynamic Programming, Memoization

**Language:** C++

## Intuition

We need to check whether `s2` can be obtained by recursively splitting and swapping the substrings of `s1`.

We use **Recursion + Memoization (Dynamic Programming)** to solve this problem.

At every possible splitting position, we have two choices:

1. **Without Swapping:** Keep both substrings in their original order.
2. **With Swapping:** Swap the two substrings.

If either possibility produces a valid scramble string, return `true`.

We also use memoization to store previously calculated results and avoid repeated calculations.

## Approach

1. If both strings are equal, return `true`.
2. Sort copies of both strings. If their characters are different, return `false`.
3. Create a memoization key using both strings.
4. If the result already exists in the memoization map, return the stored result.
5. Try every possible splitting position from `1` to `n - 1`.
6. Check both possibilities:
   - Without swapping.
   - With swapping.
7. If either possibility returns `true`, store and return `true`.
8. If no splitting works, store and return `false`.

## Complexity

- **Time complexity:** Approximately \(O(n^4)\), considering substring creation, sorting and recursive states.
- **Space complexity:** \(O(n^3)\) for memoization and recursion-related storage.

## Code

```cpp
class Solution {
public:
    unordered_map<string, bool> memo;

    bool solve(string s1, string s2) {

        if (s1 == s2) {
            return true;
        }

        string a = s1;
        string b = s2;

        sort(a.begin(), a.end());
        sort(b.begin(), b.end());

        if (a != b) {
            return false;
        }

        string key = s1 + "#" + s2;

        if (memo.find(key) != memo.end()) {
            return memo[key];
        }

        int n = s1.length();

        for (int i = 1; i < n; i++) {

            // Without swapping
            bool withoutSwap =
                solve(s1.substr(0, i), s2.substr(0, i)) &&
                solve(s1.substr(i), s2.substr(i));

            if (withoutSwap) {
                return memo[key] = true;
            }

            // With swapping
            bool withSwap =
                solve(s1.substr(0, i), s2.substr(n - i)) &&
                solve(s1.substr(i), s2.substr(0, n - i));

            if (withSwap) {
                return memo[key] = true;
            }
        }

        return memo[key] = false;
    }

    bool isScramble(string s1, string s2) {
        return solve(s1, s2);
    }
};
```

## Example 1

**Input:**
```text
s1 = "great"
s2 = "rgeat"
```

**Output:**
```text
true
```

## Example 2

**Input:**
```text
s1 = "abcde"
s2 = "caebd"
```

**Output:**
```text
false
```

## Example 3

**Input:**
```text
s1 = "a"
s2 = "a"
```

**Output:**
```text
true
```
