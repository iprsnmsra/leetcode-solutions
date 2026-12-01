#include <algorithm>
#include <numeric>
#include <iostream>

using namespace std;

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        auto safe_lcm = [](long long x, long long y) -> long long {
            return (x / std::gcd(x, y)) * y;
        };

        // 1. Precompute 64-bit LCMs once outside the binary search loop (zero in-loop GCDs)
        const long long la = a, lb = b, lc = c;
        const long long ab = safe_lcm(la, lb);
        const long long bc = safe_lcm(lb, lc);
        const long long ac = safe_lcm(la, lc);
        const long long abc = safe_lcm(ab, lc);

        // 2. Tight Search Interval: [min(a,b,c), min(2e9, n * min(a,b,c))]
        long long lo = min({la, lb, lc});
        long long hi = min(2000000000LL, static_cast<long long>(n) * lo);

        // 3. Monotonic Binary Search via 3-Set Inclusion-Exclusion Oracle (~31 iterations)
        while (lo < hi) {
            long long mid = lo + ((hi - lo) >> 1);
            long long count = (mid / la) + (mid / lb) + (mid / lc)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);

            if (count >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        return static_cast<int>(lo);
    }
};