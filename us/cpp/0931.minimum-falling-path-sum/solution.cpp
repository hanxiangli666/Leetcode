// Created by James at 2026/12/24 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-falling-path-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[j]：从第一行落到当前行第 j 列的最小路径和
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> dp = matrix[0];
        for (int i = 1; i < n; i++) {
            vector<int> next(n);
            for (int j = 0; j < n; j++) {
                // 只能从上一行的左上、正上、右上三个位置落下来
                int best = dp[j];
                if (j > 0) best = min(best, dp[j - 1]);
                if (j + 1 < n) best = min(best, dp[j + 1]);
                next[j] = best + matrix[i][j];
            }
            dp = next;
        }
        return *min_element(dp.begin(), dp.end());
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> matrix = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.minFallingPathSum(matrix);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
