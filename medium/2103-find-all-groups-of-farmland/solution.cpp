#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(const vector<vector<int>>& land) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int m = static_cast<int>(land.size());
        const int n = static_cast<int>(land[0].size());

        vector<vector<int>> ans;

        // Read-only sweep: zero visited arrays, zero DFS stack, zero input mutation
        for (int r = 0; r < m; ++r) {
            const int* cur_row = land[r].data();
            const int* prev_row = (r > 0) ? land[r - 1].data() : nullptr;

            int c = 0;
            while (c < n) {
                if (cur_row[c] == 0) {
                    ++c;
                    continue;
                }

                // Unique Top-Left Corner Oracle: both upper and left neighbors must be 0
                bool is_top = (prev_row == nullptr || prev_row[c] == 0);
                bool is_left = (c == 0 || cur_row[c - 1] == 0);

                if (is_top && is_left) {
                    // Walk right edge along row r
                    int c2 = c;
                    while (c2 + 1 < n && cur_row[c2 + 1] == 1) {
                        ++c2;
                    }

                    // Walk bottom edge along column c
                    int r2 = r;
                    while (r2 + 1 < m && land[r2 + 1][c] == 1) {
                        ++r2;
                    }

                    ans.push_back({r, c, r2, c2});

                    // Jump past the entire width of this rectangle (c2 + 1 is guaranteed 0)
                    c = c2 + 2;
                } else {
                    ++c;
                }
            }
        }

        return ans;
    }
};