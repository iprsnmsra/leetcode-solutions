#include <vector>
#include <iostream>

using namespace std;

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
private:
    static TreeNode* build(const int* arr, int l, int r) {
        if (l > r) {
            return nullptr;
        }

        // Overflow-safe midpoint bisection via right shift
        const int mid = l + ((r - l) >> 1);
        TreeNode* root = new TreeNode(arr[mid]);

        root->left = build(arr, l, mid - 1);
        root->right = build(arr, mid + 1, r);

        return root;
    }

public:
    TreeNode* sortedArrayToBST(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        return build(nums.data(), 0, static_cast<int>(nums.size()) - 1);
    }
};