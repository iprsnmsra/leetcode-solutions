#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int maxSelectedElements(vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 1. In-place sort to enforce monotonic frontier progression
        sort(nums.begin(), nums.end());

        // 3 scalar registers representing (dp[p - 1], dp[p], dp[p + 1])
        int dp_prev = 0;
        int dp_curr = 0;
        int dp_next = 0;

        int prev_val = -10; // Sentinel ensuring gap >= 3 on the first element
        int max_len = 1;

        // 2. Single O(N) L1 Cache Sweep with O(1) Register Sliding
        for (int x : nums) {
            int gap = x - prev_val;

            if (gap == 1) {
                dp_prev = dp_curr;
                dp_curr = dp_next;
                dp_next = 0;
            } else if (gap == 2) {
                dp_prev = dp_next;
                dp_curr = 0;
                dp_next = 0;
            } else if (gap >= 3) {
                dp_prev = 0;
                dp_curr = 0;
                dp_next = 0;
            }
            // Note: When gap == 0 (duplicate x), the register window remains intact

            // Critical ordering: update dp[x + 1] BEFORE dp[x] to prevent single-element double counting
            dp_next = max(dp_next, dp_curr + 1);
            dp_curr = max(dp_curr, dp_prev + 1);

            if (dp_next > max_len) max_len = dp_next;
            if (dp_curr > max_len) max_len = dp_curr;

            prev_val = x;
        }

        return max_len;
    }
};