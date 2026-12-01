#include <vector>
#include <algorithm>
#include <cstring>
#include <iostream>

using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        constexpr int MAX_VAL = 1500;

        // 1. Stack-Allocated Frequency & Multiple Count Tables (Zero Heap Allocation)
        int freq[MAX_VAL + 1] = {0};
        int free_copies[MAX_VAL + 1] = {0};
        int min_price = MAX_VAL + 1;

        for (const auto& item : items) {
            int f = item[0];
            int p = item[1];
            freq[f]++;
            if (p < min_price) {
                min_price = p;
            }
        }

        // 2. Harmonic Sieve: Compute free copies granted by buying 1 unit of factor f
        // Runs in sum_{f=1..1500} (1500 / f) ~= 11,834 additions with zero modulo ops
        for (int f = 1; f <= MAX_VAL; ++f) {
            if (freq[f] == 0) continue;
            int total_multiples = 0;
            for (int m = f; m <= MAX_VAL; m += f) {
                total_multiples += freq[m];
            }
            free_copies[f] = total_multiples - 1;
        }

        // 3. Stack-Allocated 1D Reverse-Swept 0/1 Knapsack (First-Copy Activation)
        // dp[c] = max copies obtained from distinct first-purchases costing at most c
        int dp[MAX_VAL + 1] = {0};

        for (const auto& item : items) {
            int p = item[1];
            if (p > budget) continue;

            int gain = 1 + free_copies[item[0]];
            for (int c = budget; c >= p; --c) {
                int cand = dp[c - p] + gain;
                if (cand > dp[c]) {
                    dp[c] = cand;
                }
            }
        }

        // 4. Greedy Unbounded Top-Off with Globally Cheapest Item (min_price)
        int max_total = 0;
        for (int c = 0; c <= budget; ++c) {
            int total = dp[c] + (budget - c) / min_price;
            if (total > max_total) {
                max_total = total;
            }
        }

        return max_total;
    }
};