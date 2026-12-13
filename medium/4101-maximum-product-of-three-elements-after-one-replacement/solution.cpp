#include <vector>
#include <cstdlib>
#include <iostream>

using namespace std;

class Solution {
public:
    long long maxProduct(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        constexpr long long MAX_LIMIT = 100000LL;
        const int n = static_cast<int>(nums.size());
        const int* ptr = nums.data();

        // Track top two magnitudes |nums[i]| in scalar registers (zero sorting, zero mutation)
        long long max1 = 0;
        long long max2 = 0;

        for (int i = 0; i < n; ++i) {
            long long mag = std::abs(static_cast<long long>(ptr[i]));
            if (mag >= max1) {
                max2 = max1;
                max1 = mag;
            } else if (mag > max2) {
                max2 = mag;
            }
        }

        // Replacement sign (+/- 10^5) always aligns with sgn(a * b) to yield |a| * |b| * 10^5
        return max1 * max2 * MAX_LIMIT;
    }
};