// Created by James at 2026/12/18 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/valid-arrangement-of-pairs/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 欧拉路径：起点是 出度 = 入度 + 1 的点（没有就随便一个），Hierholzer 后序收边再反转
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> g;
        unordered_map<int, int> deg;  // 出度 - 入度
        for (auto& p : pairs) {
            g[p[0]].push_back(p[1]);
            deg[p[0]]++;
            deg[p[1]]--;
        }
        int start = pairs[0][0];
        for (auto& [x, d] : deg)
            if (d == 1) { start = x; break; }

        vector<vector<int>> res;
        // 迭代版，避免 1e5 条边递归太深
        vector<int> st = {start};
        vector<int> nodes;
        while (!st.empty()) {
            int u = st.back();
            auto& adj = g[u];
            if (!adj.empty()) {
                int v = adj.back();
                adj.pop_back();
                st.push_back(v);
            } else {
                nodes.push_back(u);
                st.pop_back();
            }
        }
        reverse(nodes.begin(), nodes.end());
        for (int i = 0; i + 1 < (int)nodes.size(); i++) res.push_back({nodes[i], nodes[i + 1]});
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> pairs = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.validArrangement(pairs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
