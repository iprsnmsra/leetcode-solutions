#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(nums.size());
        if (n == 1) return 1;

        // 1. Flat Contiguous Suffix Array via Radix-Sorted Prefix Doubling: O(N log N)
        // Constraints guarantee 1 <= nums[i] <= 10^5, so max initial rank is <= max(n, 100000)
        int max_val = n;
        for (int x : nums) {
            if (x > max_val) max_val = x;
        }

        vector<int> sa(n), tmp_sa(n), rk(n), new_rk(n);
        vector<int> cnt(max_val + 1, 0);

        // Initial counting sort by single element (k = 0)
        for (int i = 0; i < n; ++i) cnt[nums[i]]++;
        for (int i = 1; i <= max_val; ++i) cnt[i] += cnt[i - 1];
        for (int i = n - 1; i >= 0; --i) sa[--cnt[nums[i]]] = i;

        rk[sa[0]] = 0;
        int classes = 1;
        for (int i = 1; i < n; ++i) {
            if (nums[sa[i]] != nums[sa[i - 1]]) classes++;
            rk[sa[i]] = classes - 1;
        }

        // Prefix-doubling iterations
        for (int k = 1; classes < n; k <<= 1) {
            // Sort by second key (i + k) in O(N) without extra counting pass
            int p = 0;
            for (int i = n - k; i < n; ++i) tmp_sa[p++] = i;
            for (int i = 0; i < n; ++i) {
                if (sa[i] >= k) tmp_sa[p++] = sa[i] - k;
            }

            // Radix sort by first key (rk[tmp_sa[i]])
            fill(cnt.begin(), cnt.begin() + classes, 0);
            for (int i = 0; i < n; ++i) cnt[rk[tmp_sa[i]]]++;
            for (int i = 1; i < classes; ++i) cnt[i] += cnt[i - 1];
            for (int i = n - 1; i >= 0; --i) sa[--cnt[rk[tmp_sa[i]]]] = tmp_sa[i];

            // Recompute equivalence classes
            new_rk[sa[0]] = 0;
            classes = 1;
            for (int i = 1; i < n; ++i) {
                int cur1 = rk[sa[i]], prev1 = rk[sa[i - 1]];
                int cur2 = (sa[i] + k < n) ? rk[sa[i] + k] : -1;
                int prev2 = (sa[i - 1] + k < n) ? rk[sa[i - 1] + k] : -1;
                if (cur1 != prev1 || cur2 != prev2) classes++;
                new_rk[sa[i]] = classes - 1;
            }
            rk.swap(new_rk);
        }

        // 2. Kasai's O(N) LCP Array Construction
        // lcp[r] = longest common prefix between sa[r - 1] and sa[r]
        vector<int> lcp(n + 1, 0);
        int h = 0;
        for (int i = 0; i < n; ++i) {
            int r = rk[i];
            if (r > 0) {
                int j = sa[r - 1];
                while (i + h < n && j + h < n && nums[i + h] == nums[j + h]) {
                    ++h;
                }
                lcp[r] = h;
                if (h > 0) --h;
            }
        }

        // 3. Single-Pass Adjacent-LCP Resolution: O(N)
        // Suffix at sa[r] has unique prefix of length max(lcp[r], lcp[r+1]) + 1
        // iff that length does not exceed the suffix's remaining length (n - sa[r])
        int ans = n;
        for (int r = 0; r < n; ++r) {
            int max_overlap = max(lcp[r], lcp[r + 1]);
            int suffix_len = n - sa[r];
            if (max_overlap + 1 <= suffix_len) {
                ans = min(ans, max_overlap + 1);
            }
        }

        return ans;
    }
};