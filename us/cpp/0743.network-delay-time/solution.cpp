// Created by James at 2026/12/04 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/network-delay-time/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// Dijkstra：小根堆每次弹出当前最近的节点，用它松弛邻居；最后答案是所有最短距离里的最大值，有节点到不了就返回 -1。
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);  // graph[u] = {v, w}
        for (auto& t : times) graph[t[0]].push_back({t[1], t[2]});
        const int INF = INT_MAX;
        vector<int> dist(n + 1, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;  // {dist, node}
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            for (auto [v, w] : graph[u]) {
                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INF) return -1;  // 有节点收不到信号
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> times = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.networkDelayTime(times, n, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
