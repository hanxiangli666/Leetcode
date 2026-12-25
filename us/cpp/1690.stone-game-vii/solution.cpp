// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/stone-game-vii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int stoneGameVII(vector<int>& stones) {
        int n = stones.size();
        // dp[j]（当前左端为 i）：剩下 [i, j] 时，先手最多能比后手多拿几分。
        vector<int> dp(n, 0);
        for (int i = n - 2; i >= 0; --i) {
            int sum = stones[i];
            for (int j = i + 1; j < n; ++j) {
                sum += stones[j];
                // 拿走一头得到剩下的总和，再减去对手接下来能领先的分。
                int takeLeft = sum - stones[i] - dp[j];
                int takeRight = sum - stones[j] - dp[j - 1];
                dp[j] = max(takeLeft, takeRight);
            }
        }
        return dp[n - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> stones = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.stoneGameVII(stones);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
