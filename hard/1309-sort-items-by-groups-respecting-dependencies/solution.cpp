#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 1. Lift ungrouped items (group[i] == -1) into unique singleton group IDs [m .. total_groups - 1]
        // Count total edges simultaneously to allocate flat Forward-Star buffers in one shot
        int total_groups = m;
        int total_edges = 0;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = total_groups++;
            }
            total_edges += static_cast<int>(beforeItems[i].size());
        }

        vector<int> group_cnt(total_groups, 0);
        for (int i = 0; i < n; ++i) {
            group_cnt[group[i]]++;
        }

        // 2. Dual Flat Compressed Forward-Star Graphs (Zero Nested Vector Heap Fragmentation)
        vector<int> g_head(total_groups, -1), g_to(total_edges), g_nxt(total_edges), g_indeg(total_groups, 0);
        vector<int> i_head(n, -1), i_to(total_edges), i_nxt(total_edges), i_indeg(n, 0);
        int g_edge_ptr = 0;
        int i_edge_ptr = 0;

        for (int v = 0; v < n; ++v) {
            int gv = group[v];
            for (int u : beforeItems[v]) {
                int gu = group[u];
                if (gu == gv) {
                    // Intra-group dependency: u -> v
                    i_to[i_edge_ptr] = v;
                    i_nxt[i_edge_ptr] = i_head[u];
                    i_head[u] = i_edge_ptr++;
                    i_indeg[v]++;
                } else {
                    // Inter-group dependency: gu -> gv (multigraph edges preserve exact indegree balance)
                    g_to[g_edge_ptr] = gv;
                    g_nxt[g_edge_ptr] = g_head[gu];
                    g_head[gu] = g_edge_ptr++;
                    g_indeg[gv]++;
                }
            }
        }

        // Shared flat FIFO ring/linear queue buffer for zero-allocation Kahn's algorithm
        vector<int> q(max(n, total_groups));

        // 3. Tier 1: Macro Topological Sort over Groups
        vector<int> group_order;
        group_order.reserve(total_groups);
        int q_head = 0, q_tail = 0;

        for (int g = 0; g < total_groups; ++g) {
            if (g_indeg[g] == 0) {
                q[q_tail++] = g;
            }
        }

        while (q_head < q_tail) {
            int gu = q[q_head++];
            group_order.push_back(gu);
            for (int e = g_head[gu]; e != -1; e = g_nxt[e]) {
                int gv = g_to[e];
                if (--g_indeg[gv] == 0) {
                    q[q_tail++] = gv;
                }
            }
        }

        if (static_cast<int>(group_order.size()) < total_groups) {
            return {}; // Macro-level group dependency cycle detected
        }

        // 4. Tier 2: Micro Topological Sort over Items + Contiguous Counting-Sort Scatter
        vector<int> group_offset(total_groups + 1, 0);
        for (int g = 0; g < total_groups; ++g) {
            group_offset[g + 1] = group_offset[g] + group_cnt[g];
        }

        vector<int> grouped_items(n);
        q_head = 0;
        q_tail = 0;
        int sorted_items = 0;

        for (int i = 0; i < n; ++i) {
            if (i_indeg[i] == 0) {
                q[q_tail++] = i;
            }
        }

        while (q_head < q_tail) {
            int u = q[q_head++];
            sorted_items++;
            // Scatter item directly into its group's contiguous slice in valid topological order
            grouped_items[group_offset[group[u]]++] = u;

            for (int e = i_head[u]; e != -1; e = i_nxt[e]) {
                int v = i_to[e];
                if (--i_indeg[v] == 0) {
                    q[q_tail++] = v;
                }
            }
        }

        if (sorted_items < n) {
            return {}; // Micro-level intra-group dependency cycle detected
        }

        // 5. Final Assembly: Emit contiguous group slices in topological group_order
        vector<int> ans;
        ans.reserve(n);
        for (int g : group_order) {
            int end_idx = group_offset[g];
            int start_idx = end_idx - group_cnt[g];
            for (int idx = start_idx; idx < end_idx; ++idx) {
                ans.push_back(grouped_items[idx]);
            }
        }

        return ans;
    }
};