#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // All math must use 64-bit integers to prevent 10^15 overflow limits
        long long c1 = cost1, c2 = cost2, cb = costBoth;
        long long n1 = need1, n2 = need2;

        // Critical Point 1: Buy 0 combined items
        long long cost_zero = (n1 * c1) + (n2 * c2);

        // Critical Point 2: Buy min(n1, n2) combined items (Satisfy the smaller need completely)
        long long m = min(n1, n2);
        long long cost_min = (m * cb) + ((n1 - m) * c1) + ((n2 - m) * c2);

        // Critical Point 3: Buy max(n1, n2) combined items (Satisfy both needs completely via over-purchasing)
        long long M = max(n1, n2);
        long long cost_max = (M * cb);

        // The absolute minimum is mathematically locked to one of these three vertices
        return min({cost_zero, cost_min, cost_max});
    }
};