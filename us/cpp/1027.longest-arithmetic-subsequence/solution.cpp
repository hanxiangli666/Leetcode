// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-arithmetic-subsequence/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int longestArithSeqLength(vector<int>& nums) {
        int n = nums.size();
        const int OFFSET = 500;  // 差值在 -500 到 500 之间，加 500 变成下标
        // dp[i][d]：以 nums[i] 结尾、差值为 d - OFFSET 的等差数列最大长度，0 表示还没有。
        vector<vector<int>> dp(n, vector<int>(2 * OFFSET + 1, 0));
        int best = 2;
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                int d = nums[i] - nums[j] + OFFSET;
                // nums[j] 后面接上 nums[i]：能接就加一；接不上就是新的一对，两个数长度是 2。
                int len = dp[j][d] > 0 ? dp[j][d] + 1 : 2;
                dp[i][d] = max(dp[i][d], len);
                best = max(best, dp[i][d]);
            }
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.longestArithSeqLength(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
