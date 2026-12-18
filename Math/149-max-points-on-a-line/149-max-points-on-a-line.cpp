
#include <bits/stdc++.h>
using namespace std;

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

                // Normalize slope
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

int main() {
    Solution solution;

    vector<vector<int>> points1 = {
        {1, 1},
        {2, 2},
        {3, 3}
    };

    vector<vector<int>> points2 = {
        {1, 1},
        {3, 2},
        {5, 3},
        {4, 1},
        {2, 3},
        {1, 4}
    };

    cout << "Example 1 Output: "
         << solution.maxPoints(points1) << endl;

    cout << "Example 2 Output: "
         << solution.maxPoints(points2) << endl;

    return 0;
}
