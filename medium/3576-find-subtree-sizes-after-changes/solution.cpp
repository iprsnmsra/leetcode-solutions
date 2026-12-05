#include <vector>
#include <string>
#include <cstring>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(parent.size());
        const char* str = s.data();

        // 1. Implicit-Target Forward Star Graph (No 'to[]' array needed since edge ID == child ID)
        vector<int> head(n, -1);
        vector<int> nxt(n, -1);
        for (int v = 1; v < n; ++v) {
            int p = parent[v];
            nxt[v] = head[p];
            head[p] = v;
        }

        // 2. Flat State Buffers (Zero recursive call-stack overhead)
        vector<int> new_parent = parent;
        vector<int> saved_prev(n, -1);
        vector<int> ans(n, 1);

        // Stack holds at most n + 1 entries at any instant (entry: u >= 0, exit: ~u < 0)
        vector<int> stk(n + 1);
        int top = 0;

        // 26-slot stack register tracking deepest active ancestor per character
        int last_seen[26];
        memset(last_seen, -1, sizeof(last_seen));

        // 3. Single-Pass Iterative DFS fusing Reparenting + Bottom-Up Subtree Aggregation
        stk[top++] = 0;

        while (top > 0) {
            int curr = stk[--top];

            if (curr >= 0) {
                // Preorder Entry
                int c = str[curr] - 'a';
                int prev_anc = last_seen[c];
                saved_prev[curr] = prev_anc;

                if (curr != 0 && prev_anc != -1) {
                    new_parent[curr] = prev_anc;
                }

                last_seen[c] = curr;
                stk[top++] = ~curr; // Schedule postorder exit

                for (int v = head[curr]; v != -1; v = nxt[v]) {
                    stk[top++] = v;
                }
            } else {
                // Postorder Exit: All descendants in both original & modified trees are finalized
                int node = ~curr;
                int c = str[node] - 'a';
                last_seen[c] = saved_prev[node];

                if (node != 0) {
                    ans[new_parent[node]] += ans[node];
                }
            }
        }

        return ans;
    }
};