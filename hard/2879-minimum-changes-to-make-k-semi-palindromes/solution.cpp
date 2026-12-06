#include <string>
#include <algorithm>
#include <utility>
#include <iostream>

using namespace std;

class Solution {
public:
    int minimumChanges(string s, int k) {
        // Fast I/O execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const char* str = s.data();
        constexpr int INF = 1e9;

        // 1. Stack-Allocated Cost Matrix (Zero Heap Fragmentation)
        int cost[200][200];
        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                cost[i][j] = INF;
            }
        }

        // Rolling in-place buffers for even (m = 2, 4, 6...) and odd (m = 3, 5, 7...) block counts
        int dp_even[201];
        int dp_odd[201];

        // 2. Phase 1: Anti-Diagonal Fixed-Divisor Recurrence
        // Evaluates all substrings of length L = m * d by reusing (m - 2) interior cores
        for (int d = 1; d * 2 <= n; ++d) {
            const int max_m = n / d;
            for (int m = 2; m <= max_m; ++m) {
                const int len = m * d;
                const int offset = (m - 1) * d;
                const int limit_i = n - len;
                int* dp_buf = (m & 1) ? dp_odd : dp_even;

                for (int i = 0; i <= limit_i; ++i) {
                    const char* left_blk = str + i;
                    const char* right_blk = str + i + offset;

                    // Unit-stride Hamming distance between outer d-length blocks
                    int outer_diff = 0;
                    for (int r = 0; r < d; ++r) {
                        outer_diff += (left_blk[r] != right_blk[r]);
                    }

                    // Reuse (m - 2) interior cost in O(1); safe in-place since i + d > i
                    const int total = (m >= 4) ? (dp_buf[i + d] + outer_diff) : outer_diff;
                    dp_buf[i] = total;

                    const int j = i + len - 1;
                    if (total < cost[i][j]) {
                        cost[i][j] = total;
                    }
                }
            }
        }

        // Fast-path exit when k = 1
        if (k == 1) return cost[0][n - 1];

        // 3. Phase 2: Pointer-Swapped Rolling 1D Partition DP
        int buf0[201];
        int buf1[201];
        int* prev_dp = buf0;
        int* curr_dp = buf1;

        for (int i = 0; i <= n; ++i) {
            prev_dp[i] = (i >= 2) ? cost[0][i - 1] : INF;
        }

        for (int p = 2; p <= k; ++p) {
            for (int i = 0; i <= n; ++i) curr_dp[i] = INF;

            const int min_i = 2 * p;
            const int min_j = 2 * (p - 1);

            for (int i = min_i; i <= n; ++i) {
                int best_val = INF;
                const int max_j = i - 2;
                for (int j = min_j; j <= max_j; ++j) {
                    const int cand = prev_dp[j] + cost[j][i - 1];
                    if (cand < best_val) {
                        best_val = cand;
                    }
                }
                curr_dp[i] = best_val;
            }
            swap(prev_dp, curr_dp);
        }

        return prev_dp[n];
    }
};