// Created by James at 2026/12/24 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-length-of-repeated-subarray/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[j]：以 nums1[i - 1] 和 nums2[j - 1] 结尾的公共子数组有多长
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        int n = nums2.size(), best = 0;
        vector<int> dp(n + 1, 0);
        for (int x : nums1) {
            // j 从大到小，保证 dp[j - 1] 还是上一行的值
            for (int j = n; j >= 1; j--) {
                // 子数组必须连续，不相等就断掉，从 0 重新开始
                dp[j] = x == nums2[j - 1] ? dp[j - 1] + 1 : 0;
                best = max(best, dp[j]);
            }
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums1 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums2 = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.findLength(nums1, nums2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
