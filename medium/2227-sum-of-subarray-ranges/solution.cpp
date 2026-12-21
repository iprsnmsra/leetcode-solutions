#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    long long subArrayRanges(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        const int* ptr = nums.data();

        // Stack-resident monotonic index stack (4 KB in L1 cache, zero heap allocations)
        int stk[1001];
        long long total_range = 0;

        // 1. Pass 1: Add contribution of each element as a subarray MAXIMUM
        // Pop condition (<=) ensures: strict (>) boundary on left, non-strict (>=) on right
        int top = 0;
        for (int i = 0; i <= n; ++i) {
            while (top > 0 && (i == n || ptr[stk[top - 1]] <= ptr[i])) {
                int mid = stk[--top];
                int left_bound = (top == 0) ? -1 : stk[top - 1];
                long long count = static_cast<long long>(mid - left_bound) * (i - mid);
                total_range += static_cast<long long>(ptr[mid]) * count;
            }
            stk[top++] = i;
        }

        // 2. Pass 2: Subtract contribution of each element as a subarray MINIMUM
        // Pop condition (>=) ensures: strict (<) boundary on left, non-strict (<=) on right
        top = 0;
        for (int i = 0; i <= n; ++i) {
            while (top > 0 && (i == n || ptr[stk[top - 1]] >= ptr[i])) {
                int mid = stk[--top];
                int left_bound = (top == 0) ? -1 : stk[top - 1];
                long long count = static_cast<long long>(mid - left_bound) * (i - mid);
                total_range -= static_cast<long long>(ptr[mid]) * count;
            }
            stk[top++] = i;
        }

        return total_range;
    }
};