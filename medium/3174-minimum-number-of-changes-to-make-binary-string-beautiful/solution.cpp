#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    int minChanges(string s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const char* str = s.data();
        int changes = 0;

        // Branchless stride-2 L1 cache sweep:
        // '0' (0x30) ^ '0' (0x30) = 0, '1' (0x31) ^ '1' (0x31) = 0, '0' ^ '1' = 1
        for (int i = 0; i < n; i += 2) {
            changes += (str[i] ^ str[i + 1]);
        }

        return changes;
    }
};