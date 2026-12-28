#include <utility>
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
public:
    TreeNode* invertTree(TreeNode* root) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        if (!root) {
            return nullptr;
        }

        // Stack-resident contiguous DFS stack (N <= 100 => 800 bytes, zero heap allocs)
        TreeNode* stk[100];
        int top = 0;
        stk[top++] = root;

        while (top > 0) {
            TreeNode* node = stk[--top];

            // In-place child pointer swap (compiles to register XCHG)
            std::swap(node->left, node->right);

            // Null-free pushes keep stack strictly bounded by active non-null nodes
            if (node->left)  stk[top++] = node->left;
            if (node->right) stk[top++] = node->right;
        }

        return root;
    }
};