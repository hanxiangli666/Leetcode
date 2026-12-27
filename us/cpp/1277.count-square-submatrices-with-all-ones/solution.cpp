// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/count-square-submatrices-with-all-ones/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        // dp[i][j]：以 (i, j) 为右下角的全 1 正方形，最大边长是多少。
        // 最大边长是 3，就说明边长 1、2、3 的各有一个，所以它也等于正方形的个数。
        vector<vector<int>> dp(m, vector<int>(n, 0));
        int total = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (matrix[i][j] == 0) continue;
                if (i == 0 || j == 0) {
                    dp[i][j] = 1;  // 贴着上边或左边，只能是 1×1
                } else {
                    // 被上、左、左上三个方向里最短的那个卡住。
                    dp[i][j] = min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]}) + 1;
                }
                total += dp[i][j];
            }
        }
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> matrix = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.countSquares(matrix);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
