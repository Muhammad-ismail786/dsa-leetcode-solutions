
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        stack<int> st;
        int maxArea = 0;
        int n = heights.size();

        for (int i = 0; i <= n; i++) {
            int currentHeight = (i == n) ? 0 : heights[i];

            while (!st.empty() && heights[st.top()] > currentHeight) {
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

            st.push(i);
        }

        return maxArea;
    }

    int maximalRectangle(vector<vector<char>>& matrix) {
        if (matrix.empty()) {
            return 0;
        }

        int rows = matrix.size();
        int cols = matrix[0].size();

        vector<int> heights(cols, 0);
        int maxArea = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (matrix[i][j] == '1') {
                    heights[j]++;
                } else {
                    heights[j] = 0;
                }
            }

            maxArea = max(
                maxArea,
                largestRectangleArea(heights)
            );
        }

        return maxArea;
    }
};

int main() {
    Solution solution;

    // Test Case 1
    vector<vector<char>> matrix1 = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}
    };

    cout << "Test Case 1: "
         << solution.maximalRectangle(matrix1) << endl;

    // Test Case 2
    vector<vector<char>> matrix2 = {
        {'0'}
    };

    cout << "Test Case 2: "
         << solution.maximalRectangle(matrix2) << endl;

    // Test Case 3
    vector<vector<char>> matrix3 = {
        {'1'}
    };

    cout << "Test Case 3: "
         << solution.maximalRectangle(matrix3) << endl;

    return 0;
}
