// Created by James at 2026/12/24 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/dungeon-game/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[i][j]：走进 (i, j) 之前至少要有多少血，才能活着走到终点
    // 从终点倒着推：后面需要多少血是确定的，正着推则要同时顾路径和与最低点，顾不过来
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, INT_MAX));
        // 救到公主后至少还剩 1 点血
        dp[m][n - 1] = dp[m - 1][n] = 1;
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                // 往右或往下，挑要求血量低的那条路
                int need = min(dp[i + 1][j], dp[i][j + 1]) - dungeon[i][j];
                // 血量任何时候都不能低于 1
                dp[i][j] = max(1, need);
            }
        }
        return dp[0][0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> dungeon = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.calculateMinimumHP(dungeon);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
