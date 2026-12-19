// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/shortest-path-with-alternating-colors/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges, vector<vector<int>>& blueEdges) {
        // 状态 = (节点, 最后一条边的颜色)，0 红 1 蓝
        vector<vector<int>> g[2];
        g[0].resize(n); g[1].resize(n);
        for (auto& e : redEdges) g[0][e[0]].push_back(e[1]);
        for (auto& e : blueEdges) g[1][e[0]].push_back(e[1]);
        vector<vector<int>> dist(n, vector<int>(2, -1));
        queue<pair<int,int>> q;
        dist[0][0] = dist[0][1] = 0;
        q.push({0, 0}); q.push({0, 1});
        while (!q.empty()) {
            auto [u, c] = q.front(); q.pop();
            int nc = c ^ 1;  // 下一步必须换颜色
            for (int v : g[nc][u]) {
                if (dist[v][nc] == -1) {
                    dist[v][nc] = dist[u][c] + 1;
                    q.push({v, nc});
                }
            }
        }
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            int a = dist[i][0], b = dist[i][1];
            if (a == -1) ans[i] = b;
            else if (b == -1) ans[i] = a;
            else ans[i] = min(a, b);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> redEdges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		vector<vector<int>> blueEdges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.shortestAlternatingPaths(n, redEdges, blueEdges);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
