#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        char* ptr = s.data();
        int top = 0;

        // Single-pass in-place stack compaction: top <= i invariant guarantees zero overwrite hazards
        for (int i = 0; i < n; ++i) {
            if (top > 0) {
                int diff = std::abs(ptr[top - 1] - ptr[i]);
                if (diff == 1 || diff == 25) {
                    --top;
                    continue;
                }
            }
            ptr[top++] = ptr[i];
        }

        s.resize(top);
        return s;
    }
};