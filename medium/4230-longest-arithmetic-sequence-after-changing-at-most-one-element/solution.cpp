#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int longestArithmetic(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        const int* ptr = nums.data();

        // 1. Single Flat Buffer: right_len[i] = longest arithmetic subarray starting at i
        vector<int> right_len(n, 2);
        right_len[n - 1] = 1;
        for (int i = n - 3; i >= 0; --i) {
            if (ptr[i + 1] - ptr[i] == ptr[i + 2] - ptr[i + 1]) {
                right_len[i] = right_len[i + 1] + 1;
            }
        }

        // 2. Streaming Forward Pass: left_len tracks longest arithmetic subarray ending at i - 1
        int best = std::max(right_len[0], right_len[1] + 1); // Includes replacing index 0
        int left_len = 1;

        for (int i = 1; i < n - 1; ++i) {
            // Single-side extensions by replacing nums[i]
            int cand = std::max(left_len + 1, right_len[i + 1] + 1);

            // Two-side midpoint bridge check (possible iff nums[i + 1] - nums[i - 1] is even)
            int gap = ptr[i + 1] - ptr[i - 1];
            if ((gap & 1) == 0) {
                int d = gap / 2; // Exact arithmetic division preserving negative sign
                bool left_ok = (i >= 2 && ptr[i - 1] - ptr[i - 2] == d);
                bool right_ok = (i + 2 < n && ptr[i + 2] - ptr[i + 1] == d);

                if (left_ok && right_ok) {
                    cand = std::max(cand, left_len + 1 + right_len[i + 1]);
                } else if (left_ok) {
                    cand = std::max(cand, left_len + 2);
                } else if (right_ok) {
                    cand = std::max(cand, right_len[i + 1] + 2);
                }
            }

            if (cand > best) {
                best = cand;
            }

            // Advance rolling left_len to represent the run ending at i
            if (i == 1 || ptr[i] - ptr[i - 1] == ptr[i - 1] - ptr[i - 2]) {
                ++left_len;
            } else {
                left_len = 2;
            }
        }

        // Peeled right boundary: replacing index n - 1 extends left_len by 1
        return std::max(best, left_len + 1);
    }
};