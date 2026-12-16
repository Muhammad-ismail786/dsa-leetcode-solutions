
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int candy(vector<int>& ratings) {
    int n = ratings.size();

    vector<int> candies(n, 1);

    // First pass: Left to Right
    for (int i = 1; i < n; i++) {
        if (ratings[i] > ratings[i - 1]) {
            candies[i] = candies[i - 1] + 1;
        }
    }

    // Second pass: Right to Left
    for (int i = n - 2; i >= 0; i--) {
        if (ratings[i] > ratings[i + 1]) {
            candies[i] = max(candies[i], candies[i + 1] + 1);
        }
    }

    // Calculate total candies
    int total = 0;

    for (int c : candies) {
        total += c;
    }

    return total;
}

int main() {
    vector<int> ratings1 = {1, 0, 2};
    vector<int> ratings2 = {1, 2, 2};

    cout << "Example 1: " << candy(ratings1) << endl;
    cout << "Example 2: " << candy(ratings2) << endl;

    return 0;
}
