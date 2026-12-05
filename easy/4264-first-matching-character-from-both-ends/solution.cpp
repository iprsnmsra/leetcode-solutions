#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    int firstMatchingIndex(const string& s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const char* str = s.data();
        const int limit = (n - 1) >> 1;

        // Half-domain mirror sweep: checks each symmetric pair (i, n - 1 - i) at most once
        for (int i = 0; i <= limit; ++i) {
            if (str[i] == str[n - 1 - i]) {
                return i;
            }
        }

        return -1;
    }
};