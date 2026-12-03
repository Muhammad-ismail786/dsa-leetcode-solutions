
# 60. Permutation Sequence

**Difficulty:** Hard

**Topics:** Math, Combinatorics

## Intuition

Instead of generating all possible permutations, we directly find the kth permutation using factorial mathematics.

Each position has a fixed number of possible permutations. We use factorial to determine which number should be selected at each position.

## Approach

1. Create a vector containing numbers from 1 to n.
2. Calculate the factorial of (n-1).
3. Convert k into zero-based indexing by subtracting 1.
4. Divide k by factorial to find the index of the next digit.
5. Add the selected digit to the answer.
6. Remove the selected digit from the vector.
7. Update k using the modulo operator.
8. Divide factorial by the remaining vector size.
9. Repeat until all digits are selected.

## Complexity

- **Time Complexity:** O(n²)
- **Space Complexity:** O(n)

## Code

```cpp
class Solution {
public:
    string getPermutation(int n, int k) {

        vector<int> nums;
        int fact = 1;

        for (int i = 1; i < n; i++) {
            fact *= i;
            nums.push_back(i);
        }

        nums.push_back(n);

        k--;

        string ans = "";

        while (true) {

            int index = k / fact;

            ans += to_string(nums[index]);

            nums.erase(nums.begin() + index);

            if (nums.empty()) {
                break;
            }

            k %= fact;

            fact /= nums.size();
        }

        return ans;
    }
};
```
