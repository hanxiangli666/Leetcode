// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-absolute-sum-of-any-subarray/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxAbsoluteSum(vector<int>& nums) {
        int maxEnd = 0;  // 以当前数结尾的最大子数组和（可以一个都不选）
        int minEnd = 0;  // 以当前数结尾的最小子数组和（可以一个都不选）
        int ans = 0;
        for (int x : nums) {
            maxEnd = max(maxEnd + x, 0);
            minEnd = min(minEnd + x, 0);
            // 绝对值最大的，要么是最大的正数和，要么是最小的负数和
            ans = max({ans, maxEnd, -minEnd});
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxAbsoluteSum(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
