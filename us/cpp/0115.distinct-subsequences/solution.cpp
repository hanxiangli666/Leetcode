// Created by James at 2026/12/23 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/distinct-subsequences/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[j]：s 已扫过的部分里，能选出多少个等于 t 前 j 个字符的子序列
    // 最终答案在 int 范围内，但中间值可能很大，用无符号数避免溢出报错
    int numDistinct(string s, string t) {
        int m = t.size();
        vector<unsigned long long> dp(m + 1, 0);
        dp[0] = 1;  // 空串只有一种选法：什么都不选
        for (char c : s) {
            // j 从大到小，保证 s 的这个字符只被用一次
            for (int j = m; j >= 1; j--) {
                if (t[j - 1] == c) dp[j] += dp[j - 1];
            }
        }
        return (int)dp[m];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		string t = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.numDistinct(s, t);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
