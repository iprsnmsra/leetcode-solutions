#include <vector>
#include <algorithm>
#include <utility>
#include <iostream>

using namespace std;

class Solution {
public:
    int countPyramids(const vector<vector<int>>& grid) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int m = static_cast<int>(grid.size());
        const int n = static_cast<int>(grid[0].size());

        // Minimum pyramid (height = 2) requires 2 rows and base width 3
        if (m < 2 || n < 3) {
            return 0;
        }

        // Stack-resident 1D ping-pong buffers (8 KB total, 100% L1-cache resident, zero heap allocs)
        int buf_a[1000];
        int buf_b[1000];
        int* prev = buf_a;
        int* curr = buf_b;

        int total_plots = 0;

        // 1. Pass 1: Upright Pyramids (Bottom-Up Sweep: r = m - 1 down to 0)
        const int* bottom_row = grid[m - 1].data();
        for (int c = 0; c < n; ++c) {
            prev[c] = bottom_row[c];
        }

        for (int r = m - 2; r >= 0; --r) {
            const int* row = grid[r].data();
            // Peel left and right boundary columns to keep inner loop completely branch-free
            curr[0] = row[0];
            curr[n - 1] = row[n - 1];

            for (int c = 1; c < n - 1; ++c) {
                if (row[c] == 0) {
                    curr[c] = 0;
                } else {
                    int h = 1 + std::min({prev[c - 1], prev[c], prev[c + 1]});
                    curr[c] = h;
                    total_plots += (h - 1);
                }
            }
            std::swap(prev, curr);
        }

        // 2. Pass 2: Inverse Pyramids (Top-Down Sweep: r = 0 up to m - 1)
        const int* top_row = grid[0].data();
        for (int c = 0; c < n; ++c) {
            prev[c] = top_row[c];
        }

        for (int r = 1; r < m; ++r) {
            const int* row = grid[r].data();
            curr[0] = row[0];
            curr[n - 1] = row[n - 1];

            for (int c = 1; c < n - 1; ++c) {
                if (row[c] == 0) {
                    curr[c] = 0;
                } else {
                    int h = 1 + std::min({prev[c - 1], prev[c], prev[c + 1]});
                    curr[c] = h;
                    total_plots += (h - 1);
                }
            }
            std::swap(prev, curr);
        }

        return total_plots;
    }
};