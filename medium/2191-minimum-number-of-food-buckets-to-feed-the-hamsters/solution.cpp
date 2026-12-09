#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    int minimumBuckets(const string& hamsters) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(hamsters.size());
        const char* str = hamsters.data();
        int buckets = 0;

        // Read-only single-pass greedy sweep with +2 lookahead jump
        for (int i = 0; i < n; ++i) {
            if (str[i] == '.') {
                continue;
            }

            // Greedy dominant choice: place bucket at i + 1 to also cover i + 2 if 'H'
            if (i + 1 < n && str[i + 1] == '.') {
                ++buckets;
                i += 2; // Loop increment advances i to i + 3, skipping bucket and fed neighbor
            } else if (i > 0 && str[i - 1] == '.') {
                // Right side blocked; must use left empty slot i - 1
                ++buckets;
            } else {
                // Trapped on both sides: impossible to feed hamster i
                return -1;
            }
        }

        return buckets;
    }
};