// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-number-of-points-with-cost/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long maxPoints(vector<vector<int>>& points) {
        int n = points[0].size();
        // dp[c]：处理到当前行、并且这一行选第 c 列时的最大得分
        vector<long long> dp(n, 0);
        for (auto& row : points) {
            vector<long long> best(n);  // best[c]：从上一行走到第 c 列，扣完分后最多还剩多少
            long long carry = LLONG_MIN / 2;
            for (int c = 0; c < n; c++) {       // 上一行选的列在左边：每往右走一列扣 1 分
                carry = max(carry - 1, dp[c]);
                best[c] = carry;
            }
            carry = LLONG_MIN / 2;
            for (int c = n - 1; c >= 0; c--) {  // 上一行选的列在右边：每往左走一列扣 1 分
                carry = max(carry - 1, dp[c]);
                best[c] = max(best[c], carry);
            }
            for (int c = 0; c < n; c++) dp[c] = best[c] + row[c];
        }
        return *max_element(dp.begin(), dp.end());
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> points = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.maxPoints(points);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
