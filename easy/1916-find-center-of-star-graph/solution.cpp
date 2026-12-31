#include <vector>

using namespace std;

class Solution {
public:
    int findCenter(const vector<vector<int>>& edges) {
        const int u0 = edges[0][0];
        const int v0 = edges[0][1];
        const int u1 = edges[1][0];
        const int v1 = edges[1][1];

        return (u0 == u1 || u0 == v1) ? u0 : v0;
    }
};