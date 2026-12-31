#include <vector>
#include <climits>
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
    const int* pre;
    const int* in;
    int n;
    int pre_idx;
    int in_idx;

    TreeNode* build(int stop_val) {
        if (pre_idx == n || in[in_idx] == stop_val) {
            return nullptr;
        }
        TreeNode* root = new TreeNode(pre[pre_idx++]);
        root->left = build(root->val);
        ++in_idx;
        root->right = build(stop_val);

        return root;
    }

public:
    TreeNode* buildTree(const vector<int>& preorder, const vector<int>& inorder) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        pre = preorder.data();
        in = inorder.data();
        n = static_cast<int>(preorder.size());
        pre_idx = 0;
        in_idx = 0;

        return build(INT_MIN);
    }
};