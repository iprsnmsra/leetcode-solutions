#include <vector>
#include <algorithm>
#include <numeric>
#include <iostream>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(items.size());

        // 1. Contiguous Frequency Table & Global Minimum Price Scan: O(N)
        vector<int> freq(n + 1, 0);
        long long min_price = 2e9;

        for (int i = 0; i < n; ++i) {
            freq[items[i][0]]++;
            if (items[i][1] < min_price) {
                min_price = items[i][1];
            }
        }

        // 2. Harmonic Sieve: Compute max bonus-bearing copies for each factor f: O(N log N)
        // Runs in sum_{f=1..N} (N / f) additions with zero modulo operations
        vector<int> cap(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            int multiples = 0;
            for (int m = f; m <= n; m += f) {
                multiples += freq[m];
            }
            cap[f] = multiples - 1;
        }

        // 3. Sort item indices ascending by price: O(N log N)
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return items[a][1] < items[b][1];
        });

        // 4. Greedy Marginal-Cost Sweep + Exact Integer Remainder Boundary Check: O(N)
        long long rem = budget;
        long long copies = 0;
        long long best = rem / min_price;
        const long long limit_price = 2 * min_price;

        for (int idx : order) {
            long long p = items[idx][1];
            if (p > limit_price || rem < p) {
                break;
            }

            long long c = cap[items[idx][0]];
            if (c == 0) continue;

            long long take = min(c, rem / p);
            if (take > 0) {
                // Check skipping the last unit in case remainder aligns better with min_price
                if (take > 1) {
                    long long rem_prev = rem - (take - 1) * p;
                    long long cand_prev = copies + 2 * (take - 1) + rem_prev / min_price;
                    if (cand_prev > best) best = cand_prev;
                }

                rem -= take * p;
                copies += 2 * take;

                long long cand = copies + rem / min_price;
                if (cand > best) best = cand;
            }
        }

        return best;
    }
};