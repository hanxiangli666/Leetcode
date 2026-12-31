// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-ways-to-reach-a-position-after-exactly-k-steps/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numberOfWays(int startPos, int endPos, int k) {
        const int MOD = 1e9 + 7;
        int d = abs(startPos - endPos);
        // 走不到，或者多出来的步数凑不成一来一回
        if (d > k || (k - d) % 2) return 0;
        // 朝终点走 r 步，其余往回走：k 步里挑 r 步，一共 C(k, r) 种
        int r = (k + d) / 2;
        // dp[j]：目前这些步里挑 j 步的挑法数
        vector<int> dp(r + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= k; i++) {
            for (int j = min(i, r); j >= 1; j--) dp[j] = (dp[j] + dp[j - 1]) % MOD;
        }
        return dp[r];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int startPos = LeetCodeIO::deserialize<int>(cin);
		int endPos = LeetCodeIO::deserialize<int>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numberOfWays(startPos, endPos, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
