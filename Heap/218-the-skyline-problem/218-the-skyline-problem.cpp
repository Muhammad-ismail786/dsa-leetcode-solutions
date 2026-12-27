
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {

        vector<pair<int, pair<int, int>>> events;

        // Create building start and end events
        for (auto& b : buildings) {
            events.push_back({b[0], {-b[2], b[1]}});
            events.push_back({b[1], {0, b[1]}});
        }

        // Sort all events
        sort(events.begin(), events.end());

        // Max Heap: {height, right}
        priority_queue<pair<int, int>> pq;

        // Ground level
        pq.push({0, INT_MAX});

        vector<vector<int>> result;

        // Process all events
        for (auto& event : events) {

            int x = event.first;
            int height = event.second.first;
            int right = event.second.second;

            // Building starts
            if (height < 0) {
                pq.push({-height, right});
            }

            // Remove expired buildings
            while (!pq.empty() && pq.top().second <= x) {
                pq.pop();
            }

            // Current maximum height
            int currentHeight = pq.top().first;

            // Add key point if height changes
            if (result.empty() ||
                result.back()[1] != currentHeight) {

                result.push_back({x, currentHeight});
            }
        }

        return result;
    }
};

void printSkyline(const vector<vector<int>>& skyline) {

    cout << "[";

    for (int i = 0; i < skyline.size(); i++) {

        cout << "[" << skyline[i][0]
             << "," << skyline[i][1] << "]";

        if (i != skyline.size() - 1) {
            cout << ",";
        }
    }

    cout << "]" << endl;
}

int main() {

    Solution solution;

    // Example 1
    vector<vector<int>> buildings1 = {
        {2, 9, 10},
        {3, 7, 15},
        {5, 12, 12},
        {15, 20, 10},
        {19, 24, 8}
    };

    vector<vector<int>> expected1 = {
        {2, 10},
        {3, 15},
        {7, 12},
        {12, 0},
        {15, 10},
        {20, 8},
        {24, 0}
    };

    vector<vector<int>> result1 =
        solution.getSkyline(buildings1);

    cout << "Example 1:" << endl;
    cout << "Output:   ";
    printSkyline(result1);

    cout << "Expected: ";
    printSkyline(expected1);

    cout << "Status: "
         << (result1 == expected1 ? "PASSED" : "FAILED")
         << "\n\n";


    // Example 2
    vector<vector<int>> buildings2 = {
        {0, 2, 3},
        {2, 5, 3}
    };

    vector<vector<int>> expected2 = {
        {0, 3},
        {5, 0}
    };

    vector<vector<int>> result2 =
        solution.getSkyline(buildings2);

    cout << "Example 2:" << endl;
    cout << "Output:   ";
    printSkyline(result2);

    cout << "Expected: ";
    printSkyline(expected2);

    cout << "Status: "
         << (result2 == expected2 ? "PASSED" : "FAILED")
         << endl;

    return 0;
}
