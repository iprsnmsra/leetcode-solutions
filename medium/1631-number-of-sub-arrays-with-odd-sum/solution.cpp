#include <vector>
#include <iostream>

using namespace std;

class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        constexpr int MOD = 1e9 + 7;
        int parity = 0;
        long long odd_prefixes = 0;
        for (int x : arr) {
            parity ^= (x & 1);
            odd_prefixes += parity;
        }
        long long even_prefixes = static_cast<long long>(arr.size() + 1) - odd_prefixes;
        return static_cast<int>((even_prefixes * odd_prefixes) % MOD);
    }
};