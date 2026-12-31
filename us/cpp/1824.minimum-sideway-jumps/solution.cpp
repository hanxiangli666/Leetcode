// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-sideway-jumps/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minSideJumps(vector<int>& obstacles) {
        const int INF = 1e9;
        // dp[j]：走到当前点、站在第 j+1 条跑道上，最少侧跳几次
        vector<int> dp = {1, 0, 1};
        for (size_t i = 1; i < obstacles.size(); i++) {
            int block = obstacles[i] - 1;
            // 有石头的跑道站不了
            if (block >= 0) dp[block] = INF;
            int best = min({dp[0], dp[1], dp[2]});
            for (int j = 0; j < 3; j++) {
                // 要么直着过来，要么从最省的那条跑道跳过来
                if (j != block) dp[j] = min(dp[j], best + 1);
            }
        }
        return min({dp[0], dp[1], dp[2]});
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> obstacles = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.minSideJumps(obstacles);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
