// Created by James at 2026/12/26 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/palindrome-partitioning-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minCut(string s) {
        int n = s.size();
        // pal[i][j]：s[i..j] 是不是回文串。
        vector<vector<char>> pal(n, vector<char>(n, 0));
        // dp[j]：把 s[0..j] 切成一段段回文，最少切几刀。
        vector<int> dp(n);
        for (int j = 0; j < n; ++j) {
            dp[j] = j;  // 最坏情况：每个字符单独一段
            for (int i = 0; i <= j; ++i) {
                // 两头相同，并且中间也是回文（中间不超过一个字符时一定是）。
                pal[i][j] = s[i] == s[j] && (j - i < 2 || pal[i + 1][j - 1]);
                if (!pal[i][j]) continue;
                // 最后一段是 s[i..j]：从头开始就不用切，否则在 i 前面切一刀。
                dp[j] = min(dp[j], i == 0 ? 0 : dp[i - 1] + 1);
            }
        }
        return dp[n - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.minCut(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
