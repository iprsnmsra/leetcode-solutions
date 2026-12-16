#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        // Optimization: Fast I/O execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int n = nums.size();
        if (n == 0) return 0;

        int max_len = 1;
        int inc_len = 1;
        int dec_len = 1;

        // Single O(N) L1 Cache Contiguous Forward Sweep
        for (int i = 1; i < n; ++i) {
            if (nums[i] > nums[i - 1]) {
                inc_len++;
                dec_len = 1; // Strict decrease broken
            } else if (nums[i] < nums[i - 1]) {
                dec_len++;
                inc_len = 1; // Strict increase broken
            } else {
                // Plateau: Both strict conditions annihilated
                inc_len = 1;
                dec_len = 1;
            }
            
            // Continuous max aggregation
            if (inc_len > max_len) max_len = inc_len;
            if (dec_len > max_len) max_len = dec_len;
        }

        return max_len;
    }
};