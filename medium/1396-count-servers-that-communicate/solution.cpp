#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    int countServers(vector<vector<int>>& grid) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int m = grid.size();
        int n = grid[0].size();

        int row_counts[250] = {0};
        int col_counts[250] = {0};
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    row_counts[r]++;
                    col_counts[c]++;
                }
            }
        }

        int communicable_servers = 0;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (row_counts[r] > 1 || col_counts[c] > 1) {
                        communicable_servers++;
                    }
                }
            }
        }

        return communicable_servers;
    }
};