// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/partition-array-for-maximum-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        // dp[i]：前 i 个数分好段、每段都变成段内最大值之后，总和最大是多少。
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int biggest = 0;
            // 最后一段取 len 个数，从右往左一个个加进来，顺手更新段内最大值。
            for (int len = 1; len <= k && len <= i; ++len) {
                biggest = max(biggest, arr[i - len]);
                dp[i] = max(dp[i], dp[i - len] + biggest * len);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxSumAfterPartitioning(arr, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
