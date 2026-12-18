// Created by James at 2026/12/18 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/most-stones-removed-with-same-row-or-column/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    unordered_map<int, int> parent;
    int comps = 0;
    int find(int x) {
        if (!parent.count(x)) { parent[x] = x; comps++; }
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int a, int b) {
        a = find(a), b = find(b);
        if (a != b) { parent[a] = b; comps--; }
    }

    // 把「行 r」和「列 c」当成点，石头就是连接它们的边；每个连通块最后只剩一块石头
    int removeStones(vector<vector<int>>& stones) {
        for (auto& s : stones) unite(s[0], s[1] + 20000);  // 列编号整体偏移，和行分开
        return stones.size() - comps;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> stones = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.removeStones(stones);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
