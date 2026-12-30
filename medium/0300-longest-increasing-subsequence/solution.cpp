class Solution {
public:
    int lengthOfLIS(const vector<int>& nums) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        int tails[2500];
        int len = 0;

        for (int x : nums) {
            if (len == 0 || x > tails[len - 1]) {
                tails[len++] = x;
            } else {
                *std::lower_bound(tails, tails + len, x) = x;
            }
        }

        return len;
    }
};