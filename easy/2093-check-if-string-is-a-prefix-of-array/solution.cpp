#include <vector>
#include <string>
#include <cstring>
#include <iostream>

using namespace std;

class Solution {
public:
    bool isPrefixString(const string& s, const vector<string>& words) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const char* s_ptr = s.data();
        int pos = 0;

        for (const string& w : words) {
            const int len = static_cast<int>(w.size());

            // Overshoot check: enforces whole-word boundary without reading out of bounds
            if (pos + len > n) {
                return false;
            }

            // Byte-level SIMD-accelerated comparison directly in place (zero heap allocations)
            if (std::memcmp(s_ptr + pos, w.data(), len) != 0) {
                return false;
            }

            pos += len;
            if (pos == n) {
                return true;
            }
        }

        return false;
    }
};