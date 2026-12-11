class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD = 1000000007;
        vector<vector<pair<int, int>>> adj(n);
 
        for (const vector<int>& road : roads) {
            int u = road[0];
            int v = road[1];
            int travelTime = road[2];
            adj[u].push_back({v, travelTime});
            adj[v].push_back({u, travelTime});
        }
 
        const long long INF = numeric_limits<long long>::max() / 4;
        vector<long long> dist(n, INF);
        vector<int> ways(n, 0);
 
        priority_queue<pair<long long, int>,
                       vector<pair<long long, int>>,
                       greater<pair<long long, int>>> minHeap;
 
        dist[0] = 0;
        ways[0] = 1;
        minHeap.push({0, 0});
 
        while (!minHeap.empty()) {
            auto [currentDistance, node] = minHeap.top();
            minHeap.pop();
 
            if (currentDistance != dist[node]) {
                continue;
            }
 
            for (const auto& [neighbor, travelTime] : adj[node]) {
                long long candidate = currentDistance + travelTime;
 
                if (candidate < dist[neighbor]) {
                    dist[neighbor] = candidate;
                    ways[neighbor] = ways[node];
                    minHeap.push({candidate, neighbor});
                }
                else if (candidate == dist[neighbor]) {
                    ways[neighbor] = (ways[neighbor] + ways[node]) % MOD;
                }
            }
        }
 
        return ways[n - 1];
    }
};