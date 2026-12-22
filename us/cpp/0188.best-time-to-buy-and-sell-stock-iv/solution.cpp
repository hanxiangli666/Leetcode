// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 状态是「已经买了几次 + 手里有没有股票」，买入时算用掉一次交易
    int maxProfit(int k, vector<int>& prices) {
        // hold[t]：第 t 次交易持有中的最大利润；cash[t]：做完最多 t 次交易、手里没有股票的最大利润
        vector<int> hold(k + 1, INT_MIN / 2), cash(k + 1, 0);
        for (int price : prices) {
            // t 倒着走，用到的 cash[t - 1] 还是前一天的值
            for (int t = k; t >= 1; t--) {
                cash[t] = max(cash[t], hold[t] + price);
                hold[t] = max(hold[t], cash[t - 1] - price);
            }
        }
        return cash[k];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int k = LeetCodeIO::deserialize<int>(cin);
		vector<int> prices = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxProfit(k, prices);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
