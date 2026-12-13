#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, long long k) {
        // Optimization: Fast I/O execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int n = nums.size();
        
        // 1. Memory Allocation: Flat Vector Stack ensuring zero heap fragmentation
        vector<int> stk;
        stk.reserve(n);
        
        long long current_cost = 0;
        long long valid_subarrays = 0;
        int j = n - 1; // Sliding window right boundary

        // 2. Backward Sweep: Building the Prefix Maximum Step Function
        for (int i = n - 1; i >= 0; --i) {
            
            // Absorb smaller steps into the new dominant prefix maximum
            while (!stk.empty() && nums[stk.back()] <= nums[i]) {
                int idx = stk.back();
                stk.pop_back();
                
                // The domain over which 'nums[idx]' was the prefix maximum
                int next_idx = stk.empty() ? n : stk.back();
                
                // We only accrue cost for the domain safely inside our active window [i, j]
                int right_end = min(next_idx - 1, j);
                
                if (idx <= right_end) {
                    current_cost += (long long)(nums[i] - nums[idx]) * (right_end - idx + 1);
                }
            }
            
            stk.push_back(i);
            
            // 3. Constraint Resolution: Shrink window if operations exceed K
            while (current_cost > k) {
                // O(log N) Binary Search to locate the exact step dictating j's prefix max
                auto it = lower_bound(stk.begin(), stk.end(), j, greater<int>());
                int p_max = nums[*it];
                
                // Eject j's required operational cost and shrink the window
                current_cost -= (p_max - nums[j]);
                j--;
            }
            
            // 4. Mathematical Combinatorics Validation
            valid_subarrays += (j - i + 1);
        }

        return valid_subarrays;
    }
};