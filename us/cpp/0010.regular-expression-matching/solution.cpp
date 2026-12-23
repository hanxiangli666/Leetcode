// Created by James at 2026/12/23 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/regular-expression-matching/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[i][j]：s 前 i 个字符能否被 p 前 j 个字符完整匹配
    bool isMatch(string s, string p) {
        int m = s.size(), n = p.size();
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        dp[0][0] = true;
        for (int i = 0; i <= m; i++) {  // i 从 0 开始，空串也可能匹配 "a*b*"
            for (int j = 1; j <= n; j++) {
                if (p[j - 1] == '*') {
                    // x* 用 0 次：直接跳过这两个字符
                    dp[i][j] = dp[i][j - 2];
                    // x* 再多用一次：吃掉 s 的最后一个字符，x* 还留着
                    if (i > 0 && same(s[i - 1], p[j - 2]) && dp[i - 1][j]) dp[i][j] = true;
                } else if (i > 0 && same(s[i - 1], p[j - 1])) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
            }
        }
        return dp[m][n];
    }

private:
    bool same(char c, char pattern) { return pattern == '.' || pattern == c; }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		string p = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.isMatch(s, p);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
