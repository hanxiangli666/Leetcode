// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-ways-to-build-good-strings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countGoodStrings(int low, int high, int zero, int one) {
        const int MOD = 1e9 + 7;
        // dp[i]：长度正好是 i 的字符串有几种
        vector<int> dp(high + 1, 0);
        dp[0] = 1;
        int ans = 0;
        for (int i = 1; i <= high; i++) {
            // 最后一步加的是一段 0，或者一段 1
            if (i >= zero) dp[i] = (dp[i] + dp[i - zero]) % MOD;
            if (i >= one) dp[i] = (dp[i] + dp[i - one]) % MOD;
            if (i >= low) ans = (ans + dp[i]) % MOD;
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int low = LeetCodeIO::deserialize<int>(cin);
		int high = LeetCodeIO::deserialize<int>(cin);
		int zero = LeetCodeIO::deserialize<int>(cin);
		int one = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countGoodStrings(low, high, zero, one);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
