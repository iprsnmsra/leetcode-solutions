#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int longestSubarray(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n; // Any array of length <= 2 can be made non-decreasing in <= 1 edit
        }

        const int* ptr = nums.data();

        // 1. Single Flat Buffer: right_len[i] = longest non-decreasing run starting at i
        vector<int> right_len(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (ptr[i] <= ptr[i + 1]) {
                right_len[i] = right_len[i + 1] + 1;
            }
        }

        // 2. Streaming Forward Pass: left_len lives in a single scalar register
        int best = std::max(right_len[0], right_len[1] + 1); // Includes replacing index 0
        int left_len = 1; // Non-decreasing run length ending at index i - 1

        for (int i = 1; i < n - 1; ++i) {
            // Single-side extensions by replacing nums[i]
            int cand = std::max(left_len + 1, right_len[i + 1] + 1);

            // Two-side bridge merge if nums[i - 1] <= nums[i + 1]
            if (ptr[i - 1] <= ptr[i + 1]) {
                cand = std::max(cand, left_len + 1 + right_len[i + 1]);
            }

            if (cand > best) {
                best = cand;
            }

            // Advance rolling left_len to represent the run ending at i
            left_len = (ptr[i] >= ptr[i - 1]) ? (left_len + 1) : 1;
        }

        // Peeled right boundary: replacing index n - 1 extends left_len by 1
        return std::max(best, left_len + 1);
    }
};