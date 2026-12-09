class Solution {
public:
    string digitSum(string s, int k) {
        while (s.length() > k) {
            string next_s = "";
            int n = s.length();
            
            for (int i = 0; i < n; i += k) {
                int group_sum = 0;
                for (int j = i; j < min(i + k, n); ++j) {
                    group_sum += s[j] - '0';
                }
                next_s += to_string(group_sum);
            }
            
            s = move(next_s);
        }
        
        return s;
    }
};