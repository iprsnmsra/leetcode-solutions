#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    string minWindow(const string& s, const string& t) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        cout.tie(NULL);

        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(t.size());
        if (m < n) {
            return "";
        }

        int need[128] = {0};
        for (char c : t) {
            ++need[static_cast<unsigned char>(c)];
        }

        const char* str = s.data();
        int missing = n;
        int l = 0;
        int best_start = 0;
        int best_len = m + 1;

        for (int r = 0; r < m; ++r) {
            const unsigned char rc = static_cast<unsigned char>(str[r]);
            if (need[rc] > 0) {
                --missing;
            }
            --need[rc];

            while (missing == 0) {
                const int cur_len = r - l + 1;
                if (cur_len < best_len) {
                    best_len = cur_len;
                    best_start = l;
                }

                const unsigned char lc = static_cast<unsigned char>(str[l++]);
                ++need[lc];
                if (need[lc] > 0) {
                    ++missing;
                }
            }
        }

        return (best_len > m) ? "" : s.substr(best_start, best_len);
    }
};