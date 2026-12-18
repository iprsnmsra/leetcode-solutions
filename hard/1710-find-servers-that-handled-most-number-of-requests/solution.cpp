#include <vector>
#include <queue>
#include <set>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        int n = arrival.size();
        vector<int> request_count(k, 0);
        
        // Min-heap to store busy servers: {release_time, server_id}
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> busy_servers;
        
        // Set to store available server IDs
        set<int> available_servers;
        for (int i = 0; i < k; ++i) {
            available_servers.insert(i);
        }
        
        for (int i = 0; i < n; ++i) {
            long long curr_time = arrival[i];
            long long finish_time = curr_time + load[i];
            
            // Free up servers that have completed their requests by curr_time
            while (!busy_servers.empty() && busy_servers.top().first <= curr_time) {
                available_servers.insert(busy_servers.top().second);
                busy_servers.pop();
            }
            
            // If no servers are available, drop the request
            if (available_servers.empty()) {
                continue;
            }
            
            int target = i % k;
            auto it = available_servers.lower_bound(target);
            
            // If no server >= target is available, wrap around to the beginning
            if (it == available_servers.end()) {
                it = available_servers.begin();
            }
            
            int assigned_server = *it;
            available_servers.erase(it);
            
            // Record request and push to busy heap
            request_count[assigned_server]++;
            busy_servers.push({finish_time, assigned_server});
        }
        
        // Find the maximum number of requests handled by any server
        int max_requests = 0;
        for (int count : request_count) {
            max_requests = max(max_requests, count);
        }
        
        // Collect all servers that handled max_requests
        vector<int> busiest;
        for (int i = 0; i < k; ++i) {
            if (request_count[i] == max_requests) {
                busiest.push_back(i);
            }
        }
        
        return busiest;
    }
};