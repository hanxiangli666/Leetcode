// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/target-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 取正号的数之和为 P，则 P - (sum - P) = target，转成「凑出 P 有几种选法」
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (abs(target) > sum || (sum + target) % 2 != 0) return 0;
        int P = (sum + target) / 2;
        // dp[j]：用看过的数凑出 j 的选法数
        vector<int> dp(P + 1, 0);
        dp[0] = 1;
        for (int num : nums) {
            // 倒序保证每个数只用一次；num 为 0 时选法数翻倍，正好对应 +0 和 -0
            for (int j = P; j >= num; j--) dp[j] += dp[j - num];
        }
        return dp[P];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.findTargetSumWays(nums, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
