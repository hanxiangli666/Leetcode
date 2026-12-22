// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/coin-change-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 完全背包求组合数：外层硬币、内层金额，每种组合只按一个固定顺序数一次
    int change(int amount, vector<int>& coins) {
        // dp[j]：用看过的硬币凑出 j 的组合数；中间值可能超出 int，用无符号数
        vector<unsigned long long> dp(amount + 1, 0);
        dp[0] = 1;
        for (int coin : coins) {
            // 金额正着走，同一种硬币可以重复用
            for (int j = coin; j <= amount; j++) dp[j] += dp[j - coin];
        }
        return (int)dp[amount];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int amount = LeetCodeIO::deserialize<int>(cin);
		vector<int> coins = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.change(amount, coins);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
