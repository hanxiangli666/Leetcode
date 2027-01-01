// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/paint-house-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minCost(vector<int>& houses, vector<vector<int>>& cost, int m, int n, int target) {
        const int INF = 1e9;
        // dp[c][t]：刷到当前这栋，它是颜色 c，一共分成 t 个街区的最少花费
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, INF));
        for (int c = 1; c <= n; c++) {
            if (houses[0] == 0) dp[c][1] = cost[0][c - 1];
            else if (houses[0] == c) dp[c][1] = 0;
        }
        for (int i = 1; i < m; i++) {
            vector<vector<int>> next(n + 1, vector<int>(target + 1, INF));
            for (int c = 1; c <= n; c++) {
                // 去年刷过的房子只能是原来的颜色
                if (houses[i] != 0 && houses[i] != c) continue;
                int paint = houses[i] == 0 ? cost[i][c - 1] : 0;
                for (int t = 1; t <= target; t++) {
                    // 和前一栋同色：街区数不变
                    int best = dp[c][t];
                    // 和前一栋不同色：多出一个新街区
                    for (int p = 1; p <= n; p++) {
                        if (p != c) best = min(best, dp[p][t - 1]);
                    }
                    if (best < INF) next[c][t] = best + paint;
                }
            }
            dp = move(next);
        }
        int ans = INF;
        for (int c = 1; c <= n; c++) ans = min(ans, dp[c][target]);
        return ans == INF ? -1 : ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> houses = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<vector<int>> cost = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int m = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minCost(houses, cost, m, n, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
