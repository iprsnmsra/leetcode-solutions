#include <vector>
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
    vector<vector<int>> levelOrder(TreeNode* root) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        if (!root) {
            return {};
        }

        // Stack-resident contiguous FIFO queue (N <= 2000 => 16 KB, zero deque heap allocs)
        TreeNode* q[2000];
        int head = 0;
        int tail = 0;
        q[tail++] = root;

        vector<vector<int>> ans;

        while (head < tail) {
            const int level_end = tail;
            vector<int> level;
            level.reserve(level_end - head); // Exact single allocation for this level

            while (head < level_end) {
                TreeNode* node = q[head++];
                level.push_back(node->val);

                if (node->left)  q[tail++] = node->left;
                if (node->right) q[tail++] = node->right;
            }

            ans.push_back(std::move(level));
        }

        return ans;
    }
};