#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    long long minimumCost(const vector<int>& nums, const vector<int>& cost, int k) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        const int* num_ptr = nums.data();
        const int* cost_ptr = cost.data();

        // 1. Stack-Resident Prefix Arrays (N <= 1000 => ~16 KB, zero heap allocation)
        long long pref_n[1001];
        long long pref_c[1001];
        pref_n[0] = 0;
        pref_c[0] = 0;

        for (int i = 0; i < n; ++i) {
            pref_n[i + 1] = pref_n[i] + num_ptr[i];
            pref_c[i + 1] = pref_c[i] + cost_ptr[i];
        }

        const long long total_cost = pref_c[n];
        const long long lk = static_cast<long long>(k);

        // 2. Stack-Allocated Convex Hull Trick (CHT) Monotonic Deque
        // Slopes m = -pref_c[l] are strictly decreasing; queries x = pref_n[r] are strictly increasing
        long long hull_m[1001];
        long long hull_b[1001];
        int head = 0, tail = 0;

        // Seed line for first cut at index 0: m = 0, b = 0
        hull_m[tail] = 0;
        hull_b[tail] = 0;
        ++tail;

        // Exact __int128 check: returns true if line 2 is occluded (bad) between line 1 and line 3
        // For strictly decreasing slopes m1 > m2 > m3, line 2 is redundant iff
        // (b3 - b1) * (m1 - m2) <= (b2 - b1) * (m1 - m3)
        auto is_bad = [](long long m1, long long b1,
                         long long m2, long long b2,
                         long long m3, long long b3) -> bool {
            return static_cast<__int128>(b3 - b1) * (m1 - m2)
                <= static_cast<__int128>(b2 - b1) * (m1 - m3);
        };

        long long dp_r = 0;

        // 3. Single-Pass O(N) CHT Lower-Envelope Sweep
        for (int r = 1; r <= n; ++r) {
            const long long x = pref_n[r];

            // Pop lines from front that are strictly beaten at x = pref_n[r]
            while (tail - head >= 2) {
                long long y1 = hull_m[head] * x + hull_b[head];
                long long y2 = hull_m[head + 1] * x + hull_b[head + 1];
                if (y2 <= y1) {
                    ++head;
                } else {
                    break;
                }
            }

            // Optimal DP value ending at index r - 1
            dp_r = x * pref_c[r] + lk * total_cost + (hull_m[head] * x + hull_b[head]);

            // Insert new line corresponding to a cut immediately after index r - 1
            long long m_new = -pref_c[r];
            long long b_new = dp_r - lk * pref_c[r];

            while (tail - head >= 2 &&
                   is_bad(hull_m[tail - 2], hull_b[tail - 2],
                          hull_m[tail - 1], hull_b[tail - 1],
                          m_new, b_new)) {
                --tail;
            }

            hull_m[tail] = m_new;
            hull_b[tail] = b_new;
            ++tail;
        }

        return dp_r;
    }
};