#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(const vector<int>& nums, int k) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        cout.tie(NULL);

        if (k == 1) {
            return nums;
        }

        const int n = static_cast<int>(nums.size());
        const int* ptr = nums.data();

        vector<int> res(n - k + 1);
        int* out = res.data();

        vector<int> dq(n);
        int* q = dq.data();
        int head = 0;
        int tail = 0;

        for (int i = 0; i < n; ++i) {
            if (head < tail && q[head] <= i - k) {
                ++head;
            }

            const int val = ptr[i];
            while (head < tail && ptr[q[tail - 1]] <= val) {
                --tail;
            }

            q[tail++] = i;

            if (i >= k - 1) {
                out[i - k + 1] = ptr[q[head]];
            }
        }

        return res;
    }
};