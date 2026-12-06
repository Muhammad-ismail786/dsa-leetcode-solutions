# 76. Minimum Window Substring

## Intuition

We need to find the smallest substring of `s` that contains every character of `t`, including duplicate characters.

We can solve this problem using the Sliding Window technique with two pointers (`left` and `right`).

First, expand the window using the `right` pointer until all required characters are included. Then, shrink the window using the `left` pointer to find the smallest valid substring.

## Approach

1. Create a frequency array of size 128 to store the frequency of each character in `t`.
2. Initialize `left = 0` and `required = t.size()`.
3. Move the `right` pointer through string `s`.
4. If the current character is still required, decrease `required`.
5. Decrease the frequency of the current character in the array.
6. When `required == 0`, the current window contains all required characters.
7. Update the minimum window if the current window is smaller.
8. Move the `left` pointer forward to shrink the window.
9. If removing a character makes it required again, increase `required`.
10. If no valid window is found, return an empty string. Otherwise, return the smallest substring.

## Complexity

- **Time complexity:** \(O(m+n)\)
  - Building the frequency array takes \(O(n)\).
  - The sliding window takes \(O(m)\), because both pointers move forward at most `m` times.

- **Space complexity:** \(O(1)\)
  - We use a fixed-size frequency array of 128 characters.

## Code

```cpp
class Solution {
public:
    string minWindow(string s, string t) {
        if (s.size() < t.size()) {
            return "";
        }

        vector<int> freq(128, 0);

        for (char c : t) {
            freq[c]++;
        }

        int left = 0;
        int required = t.size();

        int minLength = INT_MAX;
        int start = 0;

        for (int right = 0; right < s.size(); right++) {

            if (freq[s[right]] > 0) {
                required--;
            }

            freq[s[right]]--;

            while (required == 0) {

                int windowLength = right - left + 1;

                if (windowLength < minLength) {
                    minLength = windowLength;
                    start = left;
                }

                freq[s[left]]++;

                if (freq[s[left]] > 0) {
                    required++;
                }

                left++;
            }
        }

        if (minLength == INT_MAX) {
            return "";
        }

        return s.substr(start, minLength);
    }
};
```
