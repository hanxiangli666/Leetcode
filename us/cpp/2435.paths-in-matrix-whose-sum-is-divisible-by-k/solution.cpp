// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/paths-in-matrix-whose-sum-is-divisible-by-k/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numberOfPaths(vector<vector<int>>& grid, int k) {
        const int MOD = 1e9 + 7;
        int m = grid.size(), n = grid[0].size();
        // dp[j][r]：走到当前行第 j 列，路上数字之和除以 k 余 r 的走法数
        vector<vector<int>> dp(n, vector<int>(k, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                vector<int> cur(k, 0);
                if (i == 0 && j == 0) {
                    cur[grid[0][0] % k] = 1;
                } else {
                    for (int r = 0; r < k; r++) {
                        // dp[j] 还是上一行的（从上面来），dp[j-1] 已经是这一行的（从左边来）
                        long long ways = dp[j][r];
                        if (j > 0) ways += dp[j - 1][r];
                        cur[(r + grid[i][j]) % k] = ways % MOD;
                    }
                }
                dp[j] = move(cur);
            }
        }
        return dp[n - 1][0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numberOfPaths(grid, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
