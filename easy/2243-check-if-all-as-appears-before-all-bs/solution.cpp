#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    bool checkString(const string& s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        const char* str = s.data();

        // Single L1-cache sweep with immediate short-circuit on the first 'b' -> 'a' drop
        for (int i = 1; i < n; ++i) {
            if (str[i - 1] > str[i]) {
                return false;
            }
        }

        return true;
    }
};