#include <vector>
#include <algorithm>
#include <climits>
#include <iostream>

using namespace std;

class Solution {
public:
    int minimizeSum(const vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 6 scalar hardware registers for the 3 smallest and 3 largest elements
        int min1 = INT_MAX, min2 = INT_MAX, min3 = INT_MAX;
        int max1 = INT_MIN, max2 = INT_MIN, max3 = INT_MIN;

        // Single read-only O(N) L1 cache sweep (zero heap allocation, zero mutation)
        for (int x : nums) {
            if (x < min1) {
                min3 = min2;
                min2 = min1;
                min1 = x;
            } else if (x < min2) {
                min3 = min2;
                min2 = x;
            } else if (x < min3) {
                min3 = x;
            }

            if (x > max1) {
                max3 = max2;
                max2 = max1;
                max1 = x;
            } else if (x > max2) {
                max3 = max2;
                max2 = x;
            } else if (x > max3) {
                max3 = x;
            }
        }

        // Evaluate the 3 extremal deletion strategies:
        // 1. Change 2 smallest -> span [min3, max1]
        // 2. Change 1 smallest & 1 largest -> span [min2, max2]
        // 3. Change 2 largest -> span [min1, max3]
        return min({max1 - min3, max2 - min2, max3 - min1});
    }
};