#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int m = static_cast<int>(pairs.size());

        // 1. Flat Coordinate Compression: Map [0..10^9] endpoints to dense [0..V-1] IDs
        vector<int> vals;
        vals.reserve(m * 2);
        for (const auto& p : pairs) {
            vals.push_back(p[0]);
            vals.push_back(p[1]);
        }
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        const int v_cnt = static_cast<int>(vals.size());
        auto get_id = [&](int x) -> int {
            return static_cast<int>(lower_bound(vals.begin(), vals.end(), x) - vals.begin());
        };

        // 2. Contiguous Forward-Star Graph & Net Out-Degree Tracking (Zero Hash Maps)
        vector<int> head(v_cnt, -1);
        vector<int> to(m);
        vector<int> nxt(m);
        vector<int> deg_diff(v_cnt, 0); // out_deg - in_deg

        int default_start = 0;
        for (int e = 0; e < m; ++e) {
            int u = get_id(pairs[e][0]);
            int v = get_id(pairs[e][1]);
            if (e == 0) default_start = u;

            to[e] = v;
            nxt[e] = head[u];
            head[u] = e;

            deg_diff[u]++;
            deg_diff[v]--;
        }

        // 3. Identify Eulerian Path Source (out_deg - in_deg == 1), fallback to Eulerian Circuit start
        int start_node = default_start;
        for (int i = 0; i < v_cnt; ++i) {
            if (deg_diff[i] == 1) {
                start_node = i;
                break;
            }
        }

        // 4. Iterative Destructive Hierholzer's Algorithm (Zero Recursion Stack Overhead)
        vector<int> node_stk(m + 1);
        vector<int> edge_stk(m + 1);
        int top = 0;

        node_stk[top] = start_node;
        edge_stk[top] = -1;
        top++;

        vector<vector<int>> ans(m);
        int write_pos = m;

        while (top > 0) {
            int u = node_stk[top - 1];
            int e = head[u];

            if (e != -1) {
                // Consume outgoing edge e in O(1) by advancing head[u]
                head[u] = nxt[e];
                node_stk[top] = to[e];
                edge_stk[top] = e;
                top++;
            } else {
                // Dead-end reached in current sub-tour: emit incoming edge in reverse postorder
                --top;
                int incoming_edge = edge_stk[top];
                if (incoming_edge != -1) {
                    ans[--write_pos] = std::move(pairs[incoming_edge]);
                }
            }
        }

        return ans;
    }
};