#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        int* arr = nums.data();

        // 1. Tight domain bound detection (avoids over-allocating 4 MB on small inputs)
        int max_val = 0;
        for (int i = 0; i < n; ++i) {
            if (arr[i] > max_val) max_val = arr[i];
        }
        for (const auto& op : operations) {
            if (op[1] > max_val) max_val = op[1];
        }

        // 2. Single flat contiguous value-to-index LUT (zero hash-bucket heap nodes)
        vector<int> pos(max_val + 1);
        for (int i = 0; i < n; ++i) {
            pos[arr[i]] = i;
        }

        // 3. O(M) In-Place Bijective Relocation Sweep
        for (const auto& op : operations) {
            const int old_val = op[0];
            const int new_val = op[1];
            const int idx = pos[old_val];

            arr[idx] = new_val;
            pos[new_val] = idx;
        }

        return nums;
    }
};