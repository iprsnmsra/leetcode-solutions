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
    // Follow-up: Recursive Mirror Helper (O(H) call stack)
    static bool isMirrorRecursive(const TreeNode* l, const TreeNode* r) {
        if (!l || !r) return l == r;
        if (l->val != r->val) return false;
        return isMirrorRecursive(l->left, r->right) &&
               isMirrorRecursive(l->right, r->left);
    }

public:
    // Primary: Iterative Zero-Heap Flat Pointer Stack (O(W) <= 8 KB in L1 cache)
    bool isSymmetric(TreeNode* root) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        if (!root) return true;
        TreeNode* l = root->left;
        TreeNode* r = root->right;
        if (!l && !r) return true;

        // N <= 1000 => at most 1000 pointers active on stack (8 KB, zero heap allocations)
        TreeNode* stk[1024];
        int top = 0;

        stk[top++] = l;
        stk[top++] = r;

        while (top > 0) {
            r = stk[--top];
            l = stk[--top];

            if (!l || !r) {
                if (l != r) return false;
                continue;
            }
            if (l->val != r->val) {
                return false;
            }

            // Outer mirror pair (pruned if both children are null)
            if (l->left || r->right) {
                stk[top++] = l->left;
                stk[top++] = r->right;
            }

            // Inner mirror pair (pruned if both children are null)
            if (l->right || r->left) {
                stk[top++] = l->right;
                stk[top++] = r->left;
            }
        }

        return true;
    }

    // Call this for the recursive follow-up:
    bool isSymmetricRecursive(TreeNode* root) {
        return !root || isMirrorRecursive(root->left, root->right);
    }
};