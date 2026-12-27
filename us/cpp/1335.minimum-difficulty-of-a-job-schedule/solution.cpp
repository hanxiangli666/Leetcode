// Created by James at 2026/12/27 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-difficulty-of-a-job-schedule/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        int n = jobDifficulty.size();
        if (d > n) return -1;  // 每天至少做一个任务，天数比任务多就排不出来
        const int INF = 1e9;
        // dp[k][i]：前 i 个任务用 k 天做完，难度总和最小是多少。
        vector<vector<int>> dp(d + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int k = 1; k <= d; ++k) {
            for (int i = k; i <= n; ++i) {
                int hardest = 0;  // 最后一天做第 j+1 到第 i 个任务，难度看最难的那个
                for (int j = i - 1; j >= k - 1; --j) {
                    hardest = max(hardest, jobDifficulty[j]);
                    dp[k][i] = min(dp[k][i], dp[k - 1][j] + hardest);
                }
            }
        }
        return dp[d][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> jobDifficulty = LeetCodeIO::deserialize<vector<int>>(cin);
		int d = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minDifficulty(jobDifficulty, d);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
