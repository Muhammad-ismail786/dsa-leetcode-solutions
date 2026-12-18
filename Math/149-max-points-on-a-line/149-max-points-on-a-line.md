
# 149. Max Points on a Line

## Intuition

We need to find the maximum number of points that lie on the same straight line.

We can use the slope between two points to determine whether they lie on the same line. If multiple points have the same slope from a fixed starting point, they belong to the same straight line.

To handle different fractions representing the same slope, we use GCD (Greatest Common Divisor) to simplify the slope.

## Approach

1. Iterate through each point and consider it as the starting point.
2. Calculate `dx` and `dy` between the starting point and every other point.
3. Use GCD to simplify the slope so equivalent slopes have the same representation.
4. Normalize the slope to handle negative, horizontal, and vertical lines.
5. Store each normalized slope in an unordered map and count its frequency.
6. Handle duplicate points separately.
7. Update the maximum number of points found on the same line.

Finally, return the maximum count.

## Complexity

- Time complexity: O(n² log C)

  We iterate through every pair of points and use GCD to normalize their slopes, where C represents the maximum coordinate difference.

- Space complexity: O(n)

  The hash map stores at most n-1 different slopes for each starting point.

## Code

```cpp
class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size();

        if (n <= 2) {
            return n;
        }

        int ans = 0;

        for (int i = 0; i < n; i++) {

            unordered_map<string, int> slopeCount;

            int duplicates = 0;
            int currentMax = 0;

            for (int j = i + 1; j < n; j++) {

                int dx = points[j][0] - points[i][0];
                int dy = points[j][1] - points[i][1];

                if (dx == 0 && dy == 0) {
                    duplicates++;
                    continue;
                }

                int g = gcd(abs(dx), abs(dy));

                dx /= g;
                dy /= g;

                if (dx < 0) {
                    dx = -dx;
                    dy = -dy;
                }

                if (dx == 0) {
                    dy = 1;
                }

                if (dy == 0) {
                    dx = 1;
                }

                string slope = to_string(dy) + "/" + to_string(dx);

                slopeCount[slope]++;

                currentMax = max(currentMax, slopeCount[slope]);
            }

            ans = max(ans, currentMax + duplicates + 1);
        }

        return ans;
    }
};
```
