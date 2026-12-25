// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/max-dot-product-of-two-subsequences/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size(), n = nums2.size();
        // dp[i][j]：nums1 前 i 个、nums2 前 j 个里各选一个非空子序列的最大点积。
        // 一个都没选不算合法，所以边界是负无穷，不是 0。
        const int NEG = -1e9;
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, NEG));
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                int product = nums1[i - 1] * nums2[j - 1];
                // 这一对要么是第一对（前面接 0），要么接在前面的最优结果后面。
                dp[i][j] = product + max(0, dp[i - 1][j - 1]);
                dp[i][j] = max({dp[i][j], dp[i - 1][j], dp[i][j - 1]});
            }
        }
        return dp[m][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums1 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums2 = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxDotProduct(nums1, nums2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
