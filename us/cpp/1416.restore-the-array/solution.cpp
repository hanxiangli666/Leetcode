// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/restore-the-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numberOfArrays(string s, int k) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        // dp[i]：从第 i 位开始到结尾，有几种切法
        vector<int> dp(n + 1, 0);
        dp[n] = 1;
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] == '0') continue;  // 数字不能以 0 开头
            long long num = 0, ways = 0;
            // 第一个数从 i 切到 j，超过 k 就停，最多看 10 位
            for (int j = i; j < n; j++) {
                num = num * 10 + (s[j] - '0');
                if (num > k) break;
                ways += dp[j + 1];
            }
            dp[i] = ways % MOD;
        }
        return dp[0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.numberOfArrays(s, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
