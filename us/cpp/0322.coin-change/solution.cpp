// Created by James at 2026/12/06 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/coin-change/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        // dp[i] = fewest coins to make amount i; amount + 1 means unreachable
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;
        for (int i = 1; i <= amount; i++) {
            for (int coin : coins) {
                if (coin <= i) dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
        return dp[amount] > amount ? -1 : dp[amount];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> coins = LeetCodeIO::deserialize<vector<int>>(cin);
		int amount = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.coinChange(coins, amount);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
