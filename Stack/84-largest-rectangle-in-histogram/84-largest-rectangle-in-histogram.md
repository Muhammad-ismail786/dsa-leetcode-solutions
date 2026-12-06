
# 84. Largest Rectangle in Histogram

**Difficulty:** Hard

**Topic:** Stack, Monotonic Stack

**Language:** C++

## Intuition

We are given an array of histogram bar heights, where each bar has a width of 1.

Our goal is to find the largest rectangular area that can be formed using consecutive bars.

The area of a rectangle is:

`Area = Height * Width`

We can solve this problem efficiently using a Monotonic Increasing Stack.

The stack stores the indexes of bars in increasing order of height. Whenever we encounter a smaller height, we pop taller bars from the stack and calculate the maximum possible rectangle area for each popped bar.

## Approach

1. Create a stack to store the indexes of histogram bars.
2. Iterate through the heights array.
3. If the current height is smaller than the height at the stack's top:
   - Pop the top index.
   - Use its height as the rectangle's height.
   - Calculate the rectangle's width using the current index and the new stack top.
   - Calculate the area and update the maximum area.
4. If the stack becomes empty, the width is the current index.
5. Otherwise, the width is `current index - stack top - 1`.
6. After processing all bars, use an extra height of `0` to remove all remaining indexes from the stack.
7. Return the maximum rectangle area.

## Complexity

- **Time complexity:** O(n)

  Each index is pushed and popped from the stack at most once.

- **Space complexity:** O(n)

  The stack can store up to n indexes.

## Code

```cpp
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        stack<int> st;
        int n = heights.size();
        int maxArea = 0;

        for (int i = 0; i <= n; i++) {

            int currentHeight = (i == n) ? 0 : heights[i];

            while (!st.empty() &&
                   heights[st.top()] > currentHeight) {

                int height = heights[st.top()];
                st.pop();

                int width;

                if (st.empty()) {
                    width = i;
                } else {
                    width = i - st.top() - 1;
                }

                int area = height * width;

                maxArea = max(maxArea, area);
            }

            if (i < n) {
                st.push(i);
            }
        }

        return maxArea;
    }
};
```
