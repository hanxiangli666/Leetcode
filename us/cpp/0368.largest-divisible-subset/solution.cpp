// Created by James at 2026/12/26 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/largest-divisible-subset/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        // 先排序：从小到大看，新数只要能被链上最大的数整除，就能被链上所有数整除。
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // dp[i]：以 nums[i] 结尾的整除链最长多少个数；pre[i]：链上的前一个数在哪，-1 表示没有。
        vector<int> dp(n, 1), pre(n, -1);
        int best = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[i] % nums[j] == 0 && dp[j] + 1 > dp[i]) {
                    dp[i] = dp[j] + 1;
                    pre[i] = j;
                }
            }
            if (dp[i] > dp[best]) best = i;
        }
        // 从最长链的末尾一路往回找，再翻转成从小到大。
        vector<int> res;
        for (int i = best; i != -1; i = pre[i]) res.push_back(nums[i]);
        reverse(res.begin(), res.end());
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.largestDivisibleSubset(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
