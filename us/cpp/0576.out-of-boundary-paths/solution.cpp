// Created by James at 2026/12/28 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/out-of-boundary-paths/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int findPaths(int m, int n, int maxMove, int startRow, int startColumn) {
        const int MOD = 1e9 + 7;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        // dp[r][c]：走了若干步后球还在场内、正好停在 (r, c) 的走法数。
        vector<vector<int>> dp(m, vector<int>(n, 0));
        dp[startRow][startColumn] = 1;
        int out = 0;
        for (int step = 1; step <= maxMove; ++step) {
            vector<vector<int>> next(m, vector<int>(n, 0));
            for (int r = 0; r < m; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (dp[r][c] == 0) continue;
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) {
                            out = (out + dp[r][c]) % MOD;  // 这一步出界，记进答案，球不再回来
                        } else {
                            next[nr][nc] = (next[nr][nc] + dp[r][c]) % MOD;
                        }
                    }
                }
            }
            dp = next;
        }
        return out;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int m = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);
		int maxMove = LeetCodeIO::deserialize<int>(cin);
		int startRow = LeetCodeIO::deserialize<int>(cin);
		int startColumn = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.findPaths(m, n, maxMove, startRow, startColumn);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
