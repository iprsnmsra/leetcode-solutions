#include <vector>
#include <queue>
#include <algorithm>
#include <iostream>

using namespace std;

class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        // Optimization: Fast I/O execution supremacy
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int n = servers.size();
        int m = tasks.size();
        vector<int> ans(m);

        // 1. Free Queue: Prioritizes primarily by Weight, secondarily by Index
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> free_servers;
        
        // 2. Busy Queue: Prioritizes STRICTLY by Time of completion. 
        // (Weight is irrelevant here; it gets re-evaluated when pushed back to free_servers)
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> busy_servers;

        // Initialize all servers into the free pool
        for (int i = 0; i < n; ++i) {
            free_servers.push({servers[i], i});
        }

        long long current_time = 0;

        for (int j = 0; j < m; ++j) {
            // Step A: Natural Time Progression
            current_time = max(current_time, (long long)j);

            // Step B: Flush completed servers back to the free pool
            while (!busy_servers.empty() && busy_servers.top().first <= current_time) {
                int idx = busy_servers.top().second;
                busy_servers.pop();
                free_servers.push({servers[idx], idx});
            }

            // Step C: Discrete Event Time-Warp (The O(1) jump avoiding TLE)
            if (free_servers.empty()) {
                current_time = busy_servers.top().first;
                
                while (!busy_servers.empty() && busy_servers.top().first <= current_time) {
                    int idx = busy_servers.top().second;
                    busy_servers.pop();
                    free_servers.push({servers[idx], idx});
                }
            }

            // Step D: Extract optimal server and push to busy pool
            auto [weight, idx] = free_servers.top();
            free_servers.pop();
            
            ans[j] = idx;
            busy_servers.push({current_time + tasks[j], idx});
        }

        return ans;
    }
};