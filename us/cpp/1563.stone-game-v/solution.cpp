// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/stone-game-v/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stoneValue[i];
        // dp[i][j]：只剩第 i 到第 j 堆时，Alice 还能拿多少分；只剩一堆就是 0
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                // 切成 [i, k] 和 [k+1, j]
                for (int k = i; k < j; k++) {
                    int left = pre[k + 1] - pre[i];
                    int right = pre[j + 1] - pre[k + 1];
                    // 大的那边被扔掉，小的那边计分并继续玩；一样大就两边都试
                    if (left <= right) dp[i][j] = max(dp[i][j], left + dp[i][k]);
                    if (left >= right) dp[i][j] = max(dp[i][j], right + dp[k + 1][j]);
                }
            }
        }
        return dp[0][n - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> stoneValue = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.stoneGameV(stoneValue);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
