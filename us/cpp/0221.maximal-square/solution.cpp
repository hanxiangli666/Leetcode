// Created by James at 2026/12/26 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/maximal-square/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        // dp[i][j]：以第 i 行第 j 列（从 1 数）为右下角的全 1 正方形，最大边长是多少。
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int side = 0;
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (matrix[i - 1][j - 1] == '0') continue;
                // 上、左、左上三个正方形里最小的那个决定能扩到多大。
                dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                side = max(side, dp[i][j]);
            }
        }
        // 题目要的是面积，不是边长。
        return side * side;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<char>> matrix = LeetCodeIO::deserialize<vector<vector<char>>>(cin);

		Solution obj;
		auto res = obj.maximalSquare(matrix);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
