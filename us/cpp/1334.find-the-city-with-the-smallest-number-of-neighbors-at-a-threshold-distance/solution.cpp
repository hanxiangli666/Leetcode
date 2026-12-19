// Created by James at 2026/12/19 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;
        vector<vector<int>> d(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (auto& e : edges) {
            d[e[0]][e[1]] = min(d[e[0]][e[1]], e[2]);
            d[e[1]][e[0]] = min(d[e[1]][e[0]], e[2]);
        }
        // Floyd：k 必须在最外层
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
        int ans = -1, best = INT_MAX;
        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = 0; j < n; j++)
                if (j != i && d[i][j] <= distanceThreshold) cnt++;
            if (cnt <= best) { best = cnt; ans = i; }  // 并列取编号大的
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> edges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int distanceThreshold = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.findTheCity(n, edges, distanceThreshold);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
