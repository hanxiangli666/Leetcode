// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-dice-rolls-with-target-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numRollsToTarget(int n, int k, int target) {
        const int MOD = 1e9 + 7;
        // dp[s]：已经掷过的骰子点数和正好是 s，有多少种掷法。
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        for (int dice = 1; dice <= n; ++dice) {
            vector<int> next(target + 1, 0);
            for (int s = 1; s <= target; ++s) {
                for (int face = 1; face <= k && face <= s; ++face) {
                    next[s] = (next[s] + dp[s - face]) % MOD;  // 每加一次就取模，数字才不会越滚越大
                }
            }
            dp = next;
        }
        return dp[target];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);
		int target = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numRollsToTarget(n, k, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
