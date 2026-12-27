// Created by James at 2026/12/27 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/palindrome-partitioning-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int palindromePartition(string s, int k) {
        int n = s.size();
        // cost[i][j]：把 s[i..j] 改成回文串，最少改几个字符。
        vector<vector<int>> cost(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; --i) {
            for (int j = i + 1; j < n; ++j) {
                // 两头不一样就改一个，剩下的交给中间那段。
                int inner = i + 1 <= j - 1 ? cost[i + 1][j - 1] : 0;
                cost[i][j] = inner + (s[i] != s[j] ? 1 : 0);
            }
        }
        const int INF = 1e9;
        // dp[p][i]：把前 i 个字符切成 p 段回文，最少改几个字符。
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int p = 1; p <= k; ++p) {
            for (int i = p; i <= n; ++i) {
                // 最后一段是 s[j..i-1]，前 j 个字符切成 p - 1 段，每段至少一个字符。
                for (int j = p - 1; j < i; ++j) {
                    dp[p][i] = min(dp[p][i], dp[p - 1][j] + cost[j][i - 1]);
                }
            }
        }
        return dp[k][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.palindromePartition(s, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
