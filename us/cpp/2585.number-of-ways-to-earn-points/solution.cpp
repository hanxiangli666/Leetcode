// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-ways-to-earn-points/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int waysToReachTarget(int target, vector<vector<int>>& types) {
        const int MOD = 1e9 + 7;
        // dp[s]：用看过的这几种题，正好拿 s 分的方法数
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        for (auto& t : types) {
            int count = t[0], marks = t[1];
            // 分数从大到小算，dp[s - 题数 * 分值] 还是没用过这种题时的数
            for (int s = target; s >= 0; s--) {
                long long ways = dp[s];
                // 这种题做 c 道；同一种题不分先后，只看做了几道
                for (int c = 1; c <= count && c * marks <= s; c++) {
                    ways += dp[s - c * marks];
                }
                dp[s] = ways % MOD;
            }
        }
        return dp[target];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int target = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> types = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.waysToReachTarget(target, types);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
