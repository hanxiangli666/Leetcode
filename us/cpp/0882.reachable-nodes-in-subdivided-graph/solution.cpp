// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int reachableNodes(vector<vector<int>>& edges, int maxMoves, int n) {
        vector<vector<pair<int,int>>> g(n);
        for (auto& e : edges) {
            // 边上有 cnt 个新点，相当于长度 cnt+1
            g[e[0]].push_back({e[1], e[2] + 1});
            g[e[1]].push_back({e[0], e[2] + 1});
        }
        vector<int> dist(n, INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        dist[0] = 0; pq.push({0, 0});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (auto& [v, w] : g[u]) {
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
            }
        }
        int ans = 0;
        for (int i = 0; i < n; i++) if (dist[i] <= maxMoves) ans++;
        // 每条边上的新点：两头各自剩余步数能走进来的，合起来不超过 cnt
        for (auto& e : edges) {
            int a = dist[e[0]] <= maxMoves ? maxMoves - dist[e[0]] : 0;
            int b = dist[e[1]] <= maxMoves ? maxMoves - dist[e[1]] : 0;
            ans += min(e[2], a + b);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> edges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int maxMoves = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.reachableNodes(edges, maxMoves, n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
