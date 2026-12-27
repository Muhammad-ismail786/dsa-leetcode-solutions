# 218. The Skyline Problem

**Difficulty:** Hard

**Topics:** Array, Divide and Conquer, Sweep Line, Heap (Priority Queue), Sorting

**Approach:** Sweep Line Algorithm + Max Heap

## Intuition

The main idea is to find the outer contour of all buildings by tracking the maximum active building height as we move from left to right along the x-axis.

Each building contains three values: left coordinate, right coordinate, and height.

We can solve this problem efficiently using the Sweep Line Algorithm and a Max Heap.

Instead of checking every building at every coordinate, we process building start and end events in sorted order.

The Max Heap helps us efficiently find the tallest active building at any given x-coordinate.

Whenever the maximum height changes, we add a new key point to the skyline.

## Approach

1. **Create Events:**
   - For every building, create a start event using its left coordinate and negative height.
   - Create an end event using its right coordinate and zero height.
   - Store the building's right coordinate with each event.

2. **Sort Events:**
   - Sort all events by their x-coordinate.
   - Negative heights identify building start events.

3. **Initialize Max Heap:**
   - Use a priority queue storing pairs of `{height, right}`.
   - Insert `{0, INT_MAX}` to represent the ground level.

4. **Process Events:**
   - If a building starts, insert its height and right coordinate into the heap.
   - Remove expired buildings whose right coordinate is less than or equal to the current x-coordinate.
   - The top of the heap represents the maximum active building height.

5. **Build the Skyline:**
   - Compare the current maximum height with the previous skyline height.
   - If the height changes, add `{x, currentHeight}` to the result.
   - This avoids consecutive horizontal segments with equal heights.

6. **Return Result:**
   - Return the final skyline key points.

## Complexity

- **Time complexity:** \(O(n \log n)\)
  - Creating events takes \(O(n)\).
  - Sorting \(2n\) events takes \(O(n \log n)\).
  - Each building is inserted and removed from the heap at most once, resulting in \(O(n \log n)\) heap operations.

- **Space complexity:** \(O(n)\)
  - The events array, priority queue, and result array require linear space.

## Code

```cpp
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
```

## Example

**Input:**

```cpp
buildings = {
    {2, 9, 10},
    {3, 7, 15},
    {5, 12, 12},
    {15, 20, 10},
    {19, 24, 8}
};
```

**Output:**

```cpp
{
    {2, 10},
    {3, 15},
    {7, 12},
    {12, 0},
    {15, 10},
    {20, 8},
    {24, 0}
}
```

**Explanation:**

The skyline changes whenever the maximum active building height changes. Each key point represents a change in the outer contour of the buildings.

## Key Concepts

- Sweep Line Algorithm
- Max Heap / Priority Queue
- Sorting Events
- Lazy Deletion
- Computational Geometry
