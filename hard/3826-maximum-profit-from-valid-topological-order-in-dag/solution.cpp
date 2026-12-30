#include <vector>
#include <algorithm>
#include <cstdint>
#include <iostream>

using namespace std;

class Solution {
public:
    int maxProfit(int n, const vector<vector<int>>& edges, vector<int>& score) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 1. Rearrangement Inequality Fast Path: when E == 0, sort ascending in O(N log N)
        if (edges.empty()) {
            std::sort(score.begin(), score.end());
            int total = 0;
            for (int i = 0; i < n; ++i) {
                total += score[i] * (i + 1);
            }
            return total;
        }

        // 2. Stack-resident prerequisite bitmasks (88 bytes, zero adjacency lists)
        uint32_t need[22] = {0};
        for (const auto& e : edges) {
            need[e[1]] |= (1u << e[0]);
        }

        const uint32_t full_mask = (1u << n) - 1;
        const int* sc = score.data();

        // Max profit <= 10^5 * (22 * 23 / 2) = 25,300,000 -> fits cleanly in 32-bit int
        // Saves 50% memory bandwidth (16 MB max vs 32 MB for long long)
        vector<int> dp(full_mask + 1, -1);
        int* d = dp.data();
        d[0] = 0;

        // 3. Forward Bitmask DP with CTZ bit iteration & unreachable-state pruning
        for (uint32_t mask = 0; mask < full_mask; ++mask) {
            const int cur = d[mask];
            if (cur == -1) {
                continue;
            }

            const int pos = __builtin_popcount(mask) + 1;
            uint32_t rem = full_mask ^ mask;

            while (rem) {
                const int v = __builtin_ctz(rem);
                rem &= rem - 1; // Clear lowest set bit (BLSR on BMI1)

                if ((mask & need[v]) == need[v]) {
                    const uint32_t nxt = mask | (1u << v);
                    const int cand = cur + sc[v] * pos;
                    if (cand > d[nxt]) {
                        d[nxt] = cand;
                    }
                }
            }
        }

        return d[full_mask];
    }
};