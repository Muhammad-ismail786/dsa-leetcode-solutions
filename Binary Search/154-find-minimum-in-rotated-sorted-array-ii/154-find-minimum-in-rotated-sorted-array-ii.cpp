
#include <iostream>
#include <vector>
using namespace std;

int findMin(vector<int>& nums) {
    int left = 0;
    int right = nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] < nums[right]) {
            right = mid;
        }
        else if (nums[mid] > nums[right]) {
            left = mid + 1;
        }
        else {
            right--;
        }
    }

    return nums[left];
}

int main() {
    vector<int> nums = {2, 2, 2, 0, 1};

    cout << "Minimum Element: " << findMin(nums) << endl;

    return 0;
}
