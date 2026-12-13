// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-sum-circular-subarray/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 不跨头尾：普通最大子数组和；跨头尾：总和减去中间最小的一段。
// 全是负数时，减掉的就是整个数组，等于一个都没选，所以直接返回最大的那个数。
class Solution {
public:
    int maxSubarraySumCircular(vector<int>& nums) {
        int total = 0, curMax = 0, curMin = 0;
        int maxSum = nums[0], minSum = nums[0];
        for (int x : nums) {
            curMax = max(curMax + x, x);
            maxSum = max(maxSum, curMax);
            curMin = min(curMin + x, x);
            minSum = min(minSum, curMin);
            total += x;
        }
        if (maxSum < 0) return maxSum;
        return max(maxSum, total - minSum);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxSubarraySumCircular(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
