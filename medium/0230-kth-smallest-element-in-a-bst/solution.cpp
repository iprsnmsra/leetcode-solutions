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
    int kthSmallest(TreeNode* root, int k) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // Stack-resident contiguous pointer stack (zero std::stack deque heap allocs)
        TreeNode* stk[10000];
        int top = 0;
        TreeNode* curr = root;

        // Lazy in-order traversal: stops strictly at the kth popped node in O(H + k)
        while (curr || top > 0) {
            while (curr) {
                stk[top++] = curr;
                curr = curr->left;
            }

            curr = stk[--top];
            if (--k == 0) {
                return curr->val;
            }

            curr = curr->right;
        }

        return -1; // Unreachable under valid constraints (1 <= k <= n)
    }
};