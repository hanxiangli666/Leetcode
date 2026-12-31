// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/selling-pieces-of-wood/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long sellingWood(int m, int n, vector<vector<int>>& prices) {
        // dp[h][w]：高 h 宽 w 的木头最多卖多少钱
        vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
        for (auto& p : prices) dp[p[0]][p[1]] = p[2];
        for (int h = 1; h <= m; h++) {
            for (int w = 1; w <= n; w++) {
                // 横着切一刀，两块对称，试到一半就够
                for (int i = 1; i <= h / 2; i++) dp[h][w] = max(dp[h][w], dp[i][w] + dp[h - i][w]);
                // 竖着切一刀
                for (int j = 1; j <= w / 2; j++) dp[h][w] = max(dp[h][w], dp[h][j] + dp[h][w - j]);
            }
        }
        return dp[m][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int m = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> prices = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.sellingWood(m, n, prices);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
