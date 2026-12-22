// Created by James at 2026/12/22 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/last-stone-weight-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 石头两两相撞等于分成两堆相减，让其中一堆尽量接近总和的一半
    int lastStoneWeightII(vector<int>& stones) {
        int sum = accumulate(stones.begin(), stones.end(), 0);
        int half = sum / 2;
        // dp[j]：容量为 j 时最多能装多重
        vector<int> dp(half + 1, 0);
        for (int w : stones) {
            // 倒序保证每块石头只用一次
            for (int j = half; j >= w; j--) dp[j] = max(dp[j], dp[j - w] + w);
        }
        return sum - 2 * dp[half];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> stones = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.lastStoneWeightII(stones);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
