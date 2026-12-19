// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-restricted-paths-from-first-to-last-node/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countRestrictedPaths(int n, vector<vector<int>>& edges) {
        const int MOD = 1e9 + 7;
        vector<vector<pair<int,int>>> g(n + 1);
        for (auto& e : edges) {
            g[e[0]].push_back({e[1], e[2]});
            g[e[1]].push_back({e[0], e[2]});
        }
        // 先从 n 出发跑 Dijkstra，得到每个点到 n 的距离
        vector<long long> dist(n + 1, LLONG_MAX);
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
        dist[n] = 0; pq.push({0, n});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto& [v, w] : g[u]) {
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
            }
        }
        // 受限路径只能从距离大的走向距离小的：按距离从小到大做 DP
        vector<int> order(n);
        iota(order.begin(), order.end(), 1);
        sort(order.begin(), order.end(), [&](int a, int b) { return dist[a] < dist[b]; });
        vector<long long> ways(n + 1, 0);
        ways[n] = 1;
        for (int u : order) {
            if (u == n) continue;
            for (auto& [v, w] : g[u])
                if (dist[v] < dist[u]) ways[u] = (ways[u] + ways[v]) % MOD;
            if (u == 1) break;
        }
        return ways[1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> edges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.countRestrictedPaths(n, edges);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
