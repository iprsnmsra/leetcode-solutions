#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int minLights(const vector<int>& lights) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(lights.size());
        const int* ptr = lights.data();

        // 1. Flat Difference Array for pre-existing bulb illumination ranges
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            const int v = ptr[i];
            if (v > 0) {
                const int l = std::max(0, i - v);
                const int r = std::min(n - 1, i + v);
                ++diff[l];
                --diff[r + 1];
            }
        }

        const int* d = diff.data();
        int active = 0;
        int added = 0;
        int i = 0;

        // 2. Single-pass greedy stride-3 cover with synchronized prefix sum
        while (i < n) {
            active += d[i];

            if (active == 0) {
                // Place bulb at j = i + 1 to illuminate [i, i + 1, i + 2]
                ++added;

                // Keep running prefix coverage synchronized across the jumped indices
                if (i + 1 < n) active += d[i + 1];
                if (i + 2 < n) active += d[i + 2];

                i += 3;
            } else {
                ++i;
            }
        }

        return added;
    }
};