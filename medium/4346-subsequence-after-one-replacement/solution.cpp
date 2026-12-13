#include <vector>
#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    bool canMakeSubsequence(const string& s, const string& t) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int m = static_cast<int>(s.size());
        const int n = static_cast<int>(t.size());
        if (m > n) {
            return false;
        }

        const char* s_ptr = s.data();
        const char* t_ptr = t.data();

        // 1. Single Flat Buffer: suff_start[k] = latest index in t where s[k .. m-1] starts
        // Unreachable suffixes remain -1; sentinel suff_start[m] = n
        vector<int> suff_start(m + 1, -1);
        suff_start[m] = n;

        int j = n - 1;
        for (int k = m - 1; k >= 0; --k) {
            const char target = s_ptr[k];
            while (j >= 0 && t_ptr[j] != target) {
                --j;
            }
            if (j < 0) {
                break; // s[0 .. k] cannot embed in t; suff_start[0 .. k] stay -1
            }
            suff_start[k] = j--;
        }

        // Fast-path: 0 replacements needed if entire s already embeds as a subsequence
        if (suff_start[0] >= 0) {
            return true;
        }

        // 2. Streaming Forward Prefix Sweep (O(1) register state for prefix end index)
        // t_pos tracks earliest end index in t matching s[0 .. k-1] (sentinel -1 for k = 0)
        int t_pos = -1;
        for (int k = 0; k < m; ++k) {
            // Check if replacing s[k] bridges s[0 .. k-1] and s[k+1 .. m-1] with >= 1 char in t
            if (suff_start[k + 1] != -1 && t_pos + 1 < suff_start[k + 1]) {
                return true;
            }

            // Advance prefix embedding to include s[k] unmodified
            ++t_pos;
            const char target = s_ptr[k];
            while (t_pos < n && t_ptr[t_pos] != target) {
                ++t_pos;
            }
            if (t_pos == n) {
                break; // Prefix s[0 .. k] cannot embed without modification
            }
        }

        return false;
    }
};