#include <vector>
#include <set>
#include <algorithm>
#include <climits>
#include <iostream>

using namespace std;

class Solution {
public:
    int minimumSumSubarray(vector<int>& nums, int l, int r) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int n = nums.size();

        // 1. Contiguous L1-Cache Prefix Sum Array
        vector<int> prefix(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefix[i + 1] = prefix[i] + nums[i];
        }

        // 2. Rolling Balanced BST storing prefix sums for valid start indices [i - r, i - l]
        multiset<int> window;
        int min_positive_sum = INT_MAX;

        // 3. O(N log(r - l + 1)) Sliding Sweep
        for (int i = l; i <= n; ++i) {
            // Insert newly eligible left prefix boundary (subarray length == l)
            window.insert(prefix[i - l]);

            // Evict expired left prefix boundary (subarray length would exceed r)
            if (i > r) {
                window.erase(window.find(prefix[i - r - 1]));
            }

            // Query first element >= prefix[i]; its predecessor is the largest element < prefix[i]
            auto it = window.lower_bound(prefix[i]);
            if (it != window.begin()) {
                int best_prev_prefix = *prev(it);
                min_positive_sum = min(min_positive_sum, prefix[i] - best_prev_prefix);
            }
        }

        return (min_positive_sum == INT_MAX) ? -1 : min_positive_sum;
    }
};