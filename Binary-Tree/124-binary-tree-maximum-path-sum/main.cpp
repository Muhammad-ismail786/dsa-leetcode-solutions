#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

int maxSum = INT_MIN;

int maxGain(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int left = max(0, maxGain(root->left));
    int right = max(0, maxGain(root->right));

    int currentSum = root->val + left + right;

    maxSum = max(maxSum, currentSum);

    return root->val + max(left, right);
}

int maxPathSum(TreeNode* root) {
    maxGain(root);
    return maxSum;
}

int main() {
    TreeNode* root = new TreeNode(-10);

    root->left = new TreeNode(9);
    root->right = new TreeNode(20);

    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "Maximum Path Sum: " << maxPathSum(root) << endl;

    return 0;
}
