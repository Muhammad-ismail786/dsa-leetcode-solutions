
#include <iostream>
#include <vector>
#include <string>
using namespace std;

string getPermutation(int n, int k) {

    vector<int> nums;
    int fact = 1;

    // Create numbers and calculate factorial
    for (int i = 1; i < n; i++) {
        fact *= i;
        nums.push_back(i);
    }

    nums.push_back(n);

    // Convert to zero-based indexing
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

int main() {

    int n, k;

    cout << "Enter n: ";
    cin >> n;

    cout << "Enter k: ";
    cin >> k;

    cout << "Kth Permutation: "
         << getPermutation(n, k) << endl;

    return 0;
}
