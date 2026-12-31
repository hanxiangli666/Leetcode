// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/check-if-there-is-a-valid-partition-for-the-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool validPartition(vector<int>& nums) {
        int n = nums.size();
        // dp[i]：前 i 个数能不能正好分完
        vector<char> dp(n + 1, 0);
        dp[0] = 1;
        for (int i = 2; i <= n; i++) {
            int c = nums[i - 1], b = nums[i - 2];
            // 最后两个相等，单独成一段
            if (b == c && dp[i - 2]) dp[i] = 1;
            if (i >= 3 && dp[i - 3]) {
                int a = nums[i - 3];
                // 最后三个相等，或者三个一路加 1（两处都要检查）
                if (a == b && b == c) dp[i] = 1;
                if (a + 1 == b && b + 1 == c) dp[i] = 1;
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.validPartition(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
