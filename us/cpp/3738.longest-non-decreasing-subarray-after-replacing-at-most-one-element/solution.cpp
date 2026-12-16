// Created by James at 2026/12/16 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;
        // L[i]: 以 i 结尾的最长不降段；R[i]: 以 i 开头的最长不降段
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; i++)
            if (nums[i - 1] <= nums[i]) L[i] = L[i - 1] + 1;
        for (int i = n - 2; i >= 0; i--)
            if (nums[i] <= nums[i + 1]) R[i] = R[i + 1] + 1;
        int ans = 1;
        for (int i = 0; i < n; i++) {
            // 把 nums[i] 换掉：可接左段、可接右段，左右能连上就一起接
            if (i > 0) ans = max(ans, L[i - 1] + 1);
            if (i + 1 < n) ans = max(ans, R[i + 1] + 1);
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1])
                ans = max(ans, L[i - 1] + 1 + R[i + 1]);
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
		auto res = obj.longestSubarray(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
