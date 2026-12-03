#include <vector>
#include <string>
#include <numeric>
#include <utility>
#include <iostream>

using namespace std;

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        if (pairs.empty() || n <= 1) {
            return s;
        }

        // 1. Flat Contiguous DSU (Iterative Path-Halving + Union-by-Size)
        vector<int> parent(n);
        vector<int> sz(n, 1);
        iota(parent.begin(), parent.end(), 0);

        auto find_root = [&](int x) -> int {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        for (const auto& p : pairs) {
            int ru = find_root(p[0]);
            int rv = find_root(p[1]);
            if (ru != rv) {
                if (sz[ru] < sz[rv]) {
                    swap(ru, rv);
                }
                parent[rv] = ru;
                sz[ru] += sz[rv];
            }
        }

        // 2. Flat 1D-Strided 26-Slot Counting Table (Zero Nested Heap Vectors)
        vector<int> freq(n * 26, 0);
        const char* str = s.data();

        for (int i = 0; i < n; ++i) {
            int r = find_root(i);
            freq[r * 26 + (str[i] - 'a')]++;
        }

        // 3. Single-Pass In-Place Reconstruction: O(N) Amortized
        vector<int> cursor(n, 0);
        char* out = s.data();

        for (int i = 0; i < n; ++i) {
            int r = find_root(i); // Resolve true canonical root (path-halving leaves depth <= 2)
            int base = r * 26;
            int c = cursor[r];
            while (freq[base + c] == 0) {
                ++c;
            }
            cursor[r] = c;
            freq[base + c]--;
            out[i] = static_cast<char>('a' + c);
        }

        return s;
    }
};