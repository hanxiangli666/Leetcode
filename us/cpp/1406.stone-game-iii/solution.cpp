// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/stone-game-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    string stoneGameIII(vector<int>& stoneValue) {
        int n = stoneValue.size();
        // dp[i]：从第 i 堆开始轮到我拿，我最多能比对手多多少分。
        vector<int> dp(n + 1, INT_MIN);
        dp[n] = 0;
        for (int i = n - 1; i >= 0; --i) {
            int take = 0;
            for (int x = 1; x <= 3 && i + x <= n; ++x) {
                take += stoneValue[i + x - 1];
                // 我拿走 take 分，之后换对手先手，对手能领先 dp[i+x] 分。
                dp[i] = max(dp[i], take - dp[i + x]);
            }
        }
        if (dp[0] > 0) return "Alice";
        if (dp[0] < 0) return "Bob";
        return "Tie";
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> stoneValue = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.stoneGameIII(stoneValue);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
