// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-score-of-a-path-between-two-cities/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minScore(int n, vector<vector<int>>& roads) {
        // 路可以重复走：答案就是 1 所在连通块里最短的那条边
        vector<vector<pair<int,int>>> g(n + 1);
        for (auto& r : roads) {
            g[r[0]].push_back({r[1], r[2]});
            g[r[1]].push_back({r[0], r[2]});
        }
        vector<bool> seen(n + 1, false);
        queue<int> q;
        q.push(1); seen[1] = true;
        int ans = INT_MAX;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& [v, w] : g[u]) {
                ans = min(ans, w);
                if (!seen[v]) { seen[v] = true; q.push(v); }
            }
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> roads = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.minScore(n, roads);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
