#include <string>
#include <iostream>

using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        // Optimization: Fast I/O for execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        const int n = static_cast<int>(s.size());
        char* ptr = s.data();

        // Stride-2 in-place ASCII offset sweep over odd indices only
        for (int i = 1; i < n; i += 2) {
            ptr[i] = static_cast<char>(ptr[i - 1] + (ptr[i] - '0'));
        }

        return s;
    }
};