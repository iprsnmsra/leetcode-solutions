#include <cmath>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    bool canAliceWin(int n) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        // S(10) = 10 + 9 + ... + 1 = 55; any n >= 55 completes all 10 turns (k = 10 -> false)
        int clamped_n = min(n, 55);

        // Closed-form root of k*(21 - k)/2 <= clamped_n via hardware SQRTSD instruction
        int turns = static_cast<int>((21.0 - sqrt(441.0 - 8.0 * clamped_n)) * 0.5);

        // Alice wins iff total completed moves 'turns' is odd (Z_2 parity bit)
        return (turns & 1) != 0;
    }
};