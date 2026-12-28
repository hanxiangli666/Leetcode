// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/stone-game-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int stoneGameII(vector<int>& piles) {
        int n = piles.size();
        // rest[i]：从第 i 堆到最后一共有多少石子。
        vector<int> rest(n + 1, 0);
        for (int i = n - 1; i >= 0; --i) rest[i] = rest[i + 1] + piles[i];
        // dp[i][m]：轮到我时从第 i 堆开始拿、当前 M = m，我最多能拿到多少。
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int i = n - 1; i >= 0; --i) {
            for (int m = 1; m <= n; ++m) {
                if (i + 2 * m >= n) {
                    dp[i][m] = rest[i];  // 剩下的一口气能拿完，全拿走
                    continue;
                }
                for (int x = 1; x <= 2 * m; ++x) {
                    // 我拿 x 堆后换对手；剩下的石子里，对手拿走最多的，其余都归我。
                    dp[i][m] = max(dp[i][m], rest[i] - dp[i + x][max(m, x)]);
                }
            }
        }
        return dp[0][1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> piles = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.stoneGameII(piles);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
