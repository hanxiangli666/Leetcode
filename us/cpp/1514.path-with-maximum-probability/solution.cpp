// Created by James at 2026/12/04 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/path-with-maximum-probability/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// Dijkstra 变形：概率只会越乘越小，所以用大根堆每次取当前成功率最高的节点去更新邻居。
class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int, double>>> graph(n);
        for (int i = 0; i < (int)edges.size(); i++) {
            graph[edges[i][0]].push_back({edges[i][1], succProb[i]});
            graph[edges[i][1]].push_back({edges[i][0], succProb[i]});
        }
        vector<double> prob(n, 0.0);
        priority_queue<pair<double, int>> pq;  // {prob, node}
        prob[start_node] = 1.0;
        pq.push({1.0, start_node});
        while (!pq.empty()) {
            auto [p, u] = pq.top();
            pq.pop();
            if (u == end_node) return p;
            if (p < prob[u]) continue;
            for (auto [v, w] : graph[u]) {
                if (p * w > prob[v]) {
                    prob[v] = p * w;
                    pq.push({prob[v], v});
                }
            }
        }
        return 0.0;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> edges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		vector<double> succProb = LeetCodeIO::deserialize<vector<double>>(cin);
		int start_node = LeetCodeIO::deserialize<int>(cin);
		int end_node = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxProbability(n, edges, succProb, start_node, end_node);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
