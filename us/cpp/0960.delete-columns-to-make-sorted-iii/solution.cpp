// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/delete-columns-to-make-sorted-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minDeletionSize(vector<string>& strs) {
        int m = strs[0].size();
        // dp[j]：以第 j 列结尾，最多能留下几列，使每一行都不下降。
        vector<int> dp(m, 1);
        int keep = 1;
        for (int j = 1; j < m; ++j) {
            for (int i = 0; i < j; ++i) {
                // 第 j 列能接在第 i 列后面，要求每一行都满足 row[i] <= row[j]。
                bool ok = true;
                for (auto& row : strs) {
                    if (row[i] > row[j]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) dp[j] = max(dp[j], dp[i] + 1);
            }
            keep = max(keep, dp[j]);
        }
        return m - keep;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> strs = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.minDeletionSize(strs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
