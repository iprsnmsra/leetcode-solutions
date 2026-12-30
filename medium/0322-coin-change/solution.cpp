#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int coinChange(const vector<int>& coins, int amount) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        if (amount == 0) {
            return 0;
        }

        // Stack-resident DP buffer (amount <= 10^4 => 40 KB, zero heap allocations)
        // INF = amount + 1 strictly bounds unreachable states and prevents (INT_MAX + 1) overflow
        int dp[10001];
        const int INF = amount + 1;
        std::fill_n(dp, amount + 1, INF);
        dp[0] = 0;

        // Coin-outer loop removes `if (a >= c)` branch and enables sequential cache streaming
        for (int c : coins) {
            if (c > amount) {
                continue;
            }
            for (int a = c; a <= amount; ++a) {
                const int cand = dp[a - c] + 1;
                if (cand < dp[a]) {
                    dp[a] = cand;
                }
            }
        }

        return (dp[amount] > amount) ? -1 : dp[amount];
    }
};