#include <vector>
#include <numeric>
#include <utility>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // 1. Stack-Allocated DSU Arrays (Zero Heap Allocation, L1-Cache Resident)
        int parent[1000];
        int sz[1000];
        iota(parent, parent + n, 0);
        fill(sz, sz + n, 1);

        // Iterative path-halving find: zero recursion stack overhead
        auto find_root = [&](int x) -> int {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        const int q = static_cast<int>(requests.size());
        vector<bool> result;
        result.reserve(q);

        // 2. Speculative Component Validation Sweep: O(Q * R * alpha(N))
        for (const auto& req : requests) {
            int cu = find_root(req[0]);
            int cv = find_root(req[1]);

            // Fast-path: already in the same friendship component
            if (cu == cv) {
                result.push_back(true);
                continue;
            }

            bool allowed = true;
            for (const auto& res : restrictions) {
                int rx = find_root(res[0]);
                int ry = find_root(res[1]);

                // Merging cu and cv links x and y iff {rx, ry} == {cu, cv}
                if ((rx == cu && ry == cv) || (rx == cv && ry == cu)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                // Commit union-by-size only after passing all restriction checks
                if (sz[cu] < sz[cv]) {
                    swap(cu, cv);
                }
                parent[cv] = cu;
                sz[cu] += sz[cv];
            }

            result.push_back(allowed);
        }

        return result;
    }
};