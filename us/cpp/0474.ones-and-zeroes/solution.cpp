// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/ones-and-zeroes/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 两个容量的 0-1 背包：0 的个数和 1 的个数同时受限
    int findMaxForm(vector<string>& strs, int m, int n) {
        // dp[i][j]：最多用 i 个 0、j 个 1 时能选的字符串数量
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (const string& s : strs) {
            int zeros = count(s.begin(), s.end(), '0');
            int ones = (int)s.size() - zeros;
            // 两个容量都倒着走，保证每个字符串只用一次
            for (int i = m; i >= zeros; i--) {
                for (int j = n; j >= ones; j--) {
                    dp[i][j] = max(dp[i][j], dp[i - zeros][j - ones] + 1);
                }
            }
        }
        return dp[m][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> strs = LeetCodeIO::deserialize<vector<string>>(cin);
		int m = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.findMaxForm(strs, m, n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
