# 124. Binary Tree Maximum Path Sum

## Intuition

We need to find the maximum path sum in a binary tree. The path can start and end at any node; it does not need to pass through the root.

We use DFS recursion to calculate the maximum path sum from each node.

Negative path sums are ignored because they decrease the total sum. We use `max(0, value)` to ignore negative contributions.

## Approach

1. Use a recursive function `maxGain()` to calculate the maximum path sum from each node.
2. Calculate the maximum gain from the left subtree.
3. Calculate the maximum gain from the right subtree.
4. Calculate the current path sum using the current node and both subtree gains.
5. Update the global variable `maxSum` if we find a larger path sum.
6. Return the current node value plus the maximum of the left and right gains.

We use a global variable `maxSum` to store the maximum path sum found so far.

## Complexity

- Time complexity: O(n) — We visit each node exactly once.
- Space complexity: O(h) — Recursion stack space, where `h` is the height of the tree. In the worst case, it is O(n).

## Code

\`\`\`cpp
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right)
 *         : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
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
};
\`\`\`
