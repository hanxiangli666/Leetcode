// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/2-keys-keyboard/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minSteps(int n) {
        // dp[i]：从 1 个 'A' 变成 i 个 'A' 最少要几步。
        vector<int> dp(n + 1, 0);
        for (int i = 2; i <= n; ++i) {
            dp[i] = i;  // 最笨的办法：复制最开始的 1 个 'A'，再粘贴 i - 1 次
            for (int j = 2; j * j <= i; ++j) {
                if (i % j != 0) continue;
                // 先凑出 j 个，复制 1 次、粘贴 i/j - 1 次，一共再花 i/j 步。
                dp[i] = min(dp[i], dp[j] + i / j);
                // 成对的另一个因数：先凑出 i/j 个，再花 j 步。
                dp[i] = min(dp[i], dp[i / j] + j);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minSteps(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
