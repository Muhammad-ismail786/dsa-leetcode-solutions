class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {

        vector<pair<int, pair<int, int>>> events;

        for (auto& b : buildings) {
            events.push_back({b[0], {-b[2], b[1]}});
            events.push_back({b[1], {0, b[1]}});
        }

        sort(events.begin(), events.end());

        priority_queue<pair<int, int>> pq;
        pq.push({0, INT_MAX});

        vector<vector<int>> result;

        for (auto& event : events) {

            int x = event.first;
            int height = event.second.first;
            int right = event.second.second;

            if (height < 0) {
                pq.push({-height, right});
            }

            while (!pq.empty() && pq.top().second <= x) {
                pq.pop();
            }

            int currentHeight = pq.top().first;

            if (result.empty() ||
                result.back()[1] != currentHeight) {

                result.push_back({x, currentHeight});
            }
        }

        return result;
    }
};
