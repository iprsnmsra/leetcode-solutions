#include <vector>
#include <numeric>
#include <cstdlib>
#include <cstdint>
#include <iostream>

using namespace std;

class Solution {
public:
    int minimumAverageDifference(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        const int* ptr = nums.data();

        // 1. SIMD-vectorizable 64-bit total sum accumulation (prevents 10^10 overflow)
        const long long total_sum = std::accumulate(ptr, ptr + n, 0LL);

        long long prefix_sum = 0;
        long long min_diff = INT64_MAX;
        int best_idx = 0;

        // 2. Branch-clean sweep over [0 .. n - 2] where suffix count (n - 1 - i) >= 1
        for (int i = 0; i < n - 1; ++i) {
            prefix_sum += ptr[i];
            long long left_avg = prefix_sum / (i + 1);
            long long right_avg = (total_sum - prefix_sum) / (n - 1 - i);
            long long diff = std::abs(left_avg - right_avg);

            if (diff < min_diff) {
                min_diff = diff;
                best_idx = i;
                if (min_diff == 0) {
                    return best_idx; // Theoretical floor reached at earliest index
                }
            }
        }

        // 3. Peeled terminal split at i = n - 1 (suffix count == 0 => right_avg = 0)
        long long last_diff = total_sum / n;
        if (last_diff < min_diff) {
            best_idx = n - 1;
        }

        return best_idx;
    }
};