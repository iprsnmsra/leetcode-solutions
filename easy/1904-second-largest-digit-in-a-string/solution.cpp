#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    int secondHighest(const string& s) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        cout.tie(NULL);

        unsigned mask = 0;
        for (char c : s) {
            unsigned d = static_cast<unsigned>(c - '0');
            if (d < 10u) {
                mask |= (1u << d);
            }
        }

        if (!mask) {
            return -1;
        }

        mask ^= (1u << (31 - __builtin_clz(mask)));
        return mask ? (31 - __builtin_clz(mask)) : -1;
    }
};