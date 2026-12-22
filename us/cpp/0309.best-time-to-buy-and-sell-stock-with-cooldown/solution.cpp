// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 卖出后要歇一天，所以买入只能从前天的「没有股票」状态转移
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        // dp[i][0]：前 i 天结束时没有股票；dp[i][1]：前 i 天结束时持有股票
        vector<array<int, 2>> dp(n + 1);
        dp[0] = {0, INT_MIN / 2};
        for (int i = 1; i <= n; i++) {
            int price = prices[i - 1];
            dp[i][0] = max(dp[i - 1][0], dp[i - 1][1] + price);
            // 第 1 天买入时前面没有交易，利润从 0 开始
            int before = i >= 2 ? dp[i - 2][0] : 0;
            dp[i][1] = max(dp[i - 1][1], before - price);
        }
        return dp[n][0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> prices = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxProfit(prices);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
