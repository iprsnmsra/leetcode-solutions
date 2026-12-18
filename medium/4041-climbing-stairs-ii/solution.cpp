#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // Base Step 0 (Ground level, zero cost)
        int dp0 = 0;

        // Base Step 1
        int dp1 = costs[0] + 1;
        if (n == 1) return dp1;

        // Base Step 2
        int dp2 = min(dp1 + 1, dp0 + 4) + costs[1];
        if (n == 2) return dp2;

        // 1. Hardware-Aligned L1 Cache Loop (O(1) Space)
        for (int i = 3; i <= n; ++i) {
            
            // 2. Evaluate the tight 3-step look-back window
            int current_cost = costs[i - 1];
            int dp3 = min({dp2 + 1, dp1 + 4, dp0 + 9}) + current_cost;

            // 3. Slide the scalar registers forward
            dp0 = dp1;
            dp1 = dp2;
            dp2 = dp3;
        }

        return dp2;
    }
};