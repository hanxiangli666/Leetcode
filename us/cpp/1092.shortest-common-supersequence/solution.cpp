// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/shortest-common-supersequence/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    string shortestCommonSupersequence(string str1, string str2) {
        int m = str1.size(), n = str2.size();
        // dp[i][j]：str1 前 i 个和 str2 前 j 个的最长公共子序列长度。
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (str1[i - 1] == str2[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
                else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
        // 从右下角往回走：公共字符只写一次，其余字符各写一次。
        string res;
        int i = m, j = n;
        while (i > 0 && j > 0) {
            if (str1[i - 1] == str2[j - 1]) {
                res += str1[i - 1];
                --i;
                --j;
            } else if (dp[i - 1][j] >= dp[i][j - 1]) {
                res += str1[--i];
            } else {
                res += str2[--j];
            }
        }
        while (i > 0) res += str1[--i];
        while (j > 0) res += str2[--j];
        reverse(res.begin(), res.end());
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string str1 = LeetCodeIO::deserialize<string>(cin);
		string str2 = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.shortestCommonSupersequence(str1, str2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
