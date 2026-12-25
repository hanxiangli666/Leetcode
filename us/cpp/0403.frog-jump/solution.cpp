// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/frog-jump/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        // dp[i][k]：能不能用「最后一跳长 k」落在第 i 块石头上。
        vector<vector<char>> dp(n, vector<char>(n + 2, 0));
        dp[0][0] = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = i - 1; j >= 0; --j) {
                int k = stones[i] - stones[j];
                // 跳到第 j 块时最多跳过 j 步长，下一跳最多 j + 1；再往前只会更远。
                if (k > j + 1) break;
                if (dp[j][k - 1] || dp[j][k] || dp[j][k + 1]) dp[i][k] = 1;
            }
        }
        for (char reachable : dp[n - 1]) {
            if (reachable) return true;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> stones = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.canCross(stones);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
