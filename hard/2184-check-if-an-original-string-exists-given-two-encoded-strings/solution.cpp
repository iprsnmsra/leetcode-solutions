#include <string>
#include <bitset>
#include <cctype>
#include <iostream>

using namespace std;

class Solution {
private:
    static constexpr int OFFSET = 1000;
    // Bit-packed visitation table: 41 * 41 * 2001 bits (~420 KB, L2-resident, zero heap overhead)
    bitset<2001> vis[41][41];
    const char* p1;
    const char* p2;
    int n, m;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) {
            return diff == 0;
        }

        if (vis[i][j].test(diff + OFFSET)) {
            return false;
        }
        vis[i][j].set(diff + OFFSET);

        // 1. Expand digits in s1 (1 to 3 consecutive digits)
        if (i < n && p1[i] <= '9') {
            int num = 0;
            for (int k = i; k < n && p1[k] <= '9'; ++k) {
                num = num * 10 + (p1[k] - '0');
                if (dfs(k + 1, j, diff + num)) {
                    return true;
                }
            }
            return false;
        }

        // 2. Expand digits in s2 (1 to 3 consecutive digits)
        if (j < m && p2[j] <= '9') {
            int num = 0;
            for (int k = j; k < m && p2[k] <= '9'; ++k) {
                num = num * 10 + (p2[k] - '0');
                if (dfs(i, k + 1, diff - num)) {
                    return true;
                }
            }
            return false;
        }

        // 3. Both current positions are lowercase letters (or EOF)
        if (diff == 0) {
            if (i < n && j < m && p1[i] == p2[j]) {
                return dfs(i + 1, j + 1, 0);
            }
            return false;
        }

        if (diff > 0) {
            // s1 is ahead in wildcard count; consume one letter from s2
            return (j < m) && dfs(i, j + 1, diff - 1);
        }

        // diff < 0: s2 is ahead in wildcard count; consume one letter from s1
        return (i < n) && dfs(i + 1, j, diff + 1);
    }

public:
    bool possiblyEquals(const string& s1, const string& s2) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        n = static_cast<int>(s1.size());
        m = static_cast<int>(s2.size());
        p1 = s1.data();
        p2 = s2.data();

        // Reset only the active (n+1) x (m+1) slice of bitsets
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= m; ++j) {
                vis[i][j].reset();
            }
        }

        return dfs(0, 0, 0);
    }
};