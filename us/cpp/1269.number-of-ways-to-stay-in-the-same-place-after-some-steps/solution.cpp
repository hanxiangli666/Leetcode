// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-ways-to-stay-in-the-same-place-after-some-steps/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numWays(int steps, int arrLen) {
        const int MOD = 1e9 + 7;
        // 还得走回来，所以最远只用看到 steps/2，也不能超过数组最后一格
        int far = min(steps / 2, arrLen - 1);
        // dp[i]：走完目前这些步，停在 i 的走法数
        vector<int> dp(far + 1, 0);
        dp[0] = 1;
        for (int s = 1; s <= steps; s++) {
            vector<int> next(far + 1, 0);
            for (int i = 0; i <= far; i++) {
                long long ways = dp[i];
                if (i > 0) ways += dp[i - 1];
                if (i < far) ways += dp[i + 1];
                next[i] = ways % MOD;
            }
            dp = next;
        }
        return dp[0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int steps = LeetCodeIO::deserialize<int>(cin);
		int arrLen = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numWays(steps, arrLen);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
