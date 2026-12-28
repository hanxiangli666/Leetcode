// Created by James at 2026/12/28 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/knight-dialer/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int knightDialer(int n) {
        const int MOD = 1e9 + 7;
        // from[d]：从哪些键跳一步「日」字能到 d。5 四周都跳不到，所以是空的。
        const vector<vector<int>> from = {{4, 6}, {6, 8}, {7, 9}, {4, 8}, {0, 3, 9},
                                          {}, {0, 1, 7}, {2, 6}, {1, 3}, {2, 4}};
        // dp[d]：拨出的号码以 d 结尾，有多少种。只拨一位时 10 个键都能当起点，5 也算。
        vector<int> dp(10, 1);
        for (int len = 2; len <= n; ++len) {
            vector<int> next(10, 0);
            for (int d = 0; d < 10; ++d) {
                for (int p : from[d]) next[d] = (next[d] + dp[p]) % MOD;
            }
            dp = next;
        }
        int total = 0;
        for (int ways : dp) total = (total + ways) % MOD;
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.knightDialer(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
