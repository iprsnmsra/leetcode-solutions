#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int maxLength(vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 4-bit prime factor masks for primes {2, 3, 5, 7} over domain [0..10]
        // Bit 0: 2, Bit 1: 3, Bit 2: 5, Bit 3: 7
        static constexpr int PRIME_MASK[11] = {
            0,      // 0 (unused)
            0b0000, // 1: empty prime support
            0b0001, // 2: {2}
            0b0010, // 3: {3}
            0b0001, // 4: {2}
            0b0100, // 5: {5}
            0b0011, // 6: {2, 3}
            0b1000, // 7: {7}
            0b0001, // 8: {2}
            0b0010, // 9: {3}
            0b0101  // 10: {2, 5}
        };

        const int n = static_cast<int>(nums.size());
        // Every subarray of length 2 satisfies a*b == lcm(a,b)*gcd(a,b) unconditionally
        int max_len = 2;
        int window_mask = 0;
        int left = 0;

        // Strict O(N) two-pointer sweep finding longest pairwise-coprime subarray
        for (int right = 0; right < n; ++right) {
            const int cur_mask = PRIME_MASK[nums[right]];

            // Evict from left until current element shares zero prime factors with window
            while ((window_mask & cur_mask) != 0) {
                window_mask ^= PRIME_MASK[nums[left]];
                ++left;
            }

            window_mask |= cur_mask;
            const int len = right - left + 1;
            if (len > max_len) {
                max_len = len;
            }
        }

        return max_len;
    }
};