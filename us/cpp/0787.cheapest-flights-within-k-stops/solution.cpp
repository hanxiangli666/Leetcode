// Created by James at 2026/12/04 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/cheapest-flights-within-k-stops/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// Bellman-Ford 限轮数：最多 k 次中转 = 最多坐 k+1 趟航班，所以松弛 k+1 轮；
// 每轮只能从"上一轮的结果"出发，否则一轮里会连坐好几趟，超出中转限制。
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int INF = INT_MAX;
        vector<int> dist(n, INF);
        dist[src] = 0;
        for (int round = 0; round <= k; round++) {
            vector<int> prev = dist;  // 上一轮的结果
            for (auto& f : flights) {
                int u = f[0], v = f[1], w = f[2];
                if (prev[u] != INF && prev[u] + w < dist[v]) dist[v] = prev[u] + w;
            }
        }
        return dist[dst] == INF ? -1 : dist[dst];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> flights = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int src = LeetCodeIO::deserialize<int>(cin);
		int dst = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.findCheapestPrice(n, flights, src, dst, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
