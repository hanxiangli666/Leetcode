// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-total-space-wasted-with-k-resizing-operations/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minSpaceWastedKResizing(vector<int>& nums, int k) {
        int n = nums.size();
        const int INF = 1e9;
        // 调整 k 次，就是把数组切成最多 k+1 段，每段的大小定为段内最大值
        // dp[i]：前 i 个数切成当前这么多段时，最少浪费多少
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int seg = 1; seg <= k + 1; seg++) {
            vector<int> next(n + 1, INF);
            next[0] = 0;
            for (int i = 1; i <= n; i++) {
                int biggest = 0, sum = 0;
                for (int j = i; j >= 1; j--) {  // 最后一段是第 j 到第 i 个数
                    biggest = max(biggest, nums[j - 1]);
                    sum += nums[j - 1];
                    if (dp[j - 1] == INF) continue;
                    next[i] = min(next[i], dp[j - 1] + biggest * (i - j + 1) - sum);
                }
            }
            dp = next;
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minSpaceWastedKResizing(nums, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
