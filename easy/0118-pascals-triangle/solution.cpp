#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        vector<vector<int>> res(numRows);

        for (int i = 0; i < numRows; ++i) {
            // Exact single allocation per row (zero push_back doubling)
            res[i].resize(i + 1);
            int* cur = res[i].data();

            // Peel boundary endpoints to keep the inner loop completely branch-free
            cur[0] = 1;
            cur[i] = 1;

            if (i >= 2) {
                const int* prev = res[i - 1].data();
                for (int j = 1; j < i; ++j) {
                    cur[j] = prev[j - 1] + prev[j];
                }
            }
        }

        return res;
    }
};