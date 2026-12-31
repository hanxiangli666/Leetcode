// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-white-tiles-after-covering-with-carpets/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minimumWhiteTiles(string floor, int numCarpets, int carpetLen) {
        int n = floor.size();
        // 地毯够铺满整条地板
        if ((long long)numCarpets * carpetLen >= n) return 0;
        // dp[j][i]：前 i 块砖用 j 条地毯，最少露出几块白砖
        vector<vector<int>> dp(numCarpets + 1, vector<int>(n + 1, 0));
        for (int j = 0; j <= numCarpets; j++) {
            for (int i = 1; i <= n; i++) {
                // 第 i 块不盖
                dp[j][i] = dp[j][i - 1] + (floor[i - 1] == '1');
                // 用一条地毯，右边正好盖到第 i 块
                if (j > 0) dp[j][i] = min(dp[j][i], dp[j - 1][max(0, i - carpetLen)]);
            }
        }
        return dp[numCarpets][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string floor = LeetCodeIO::deserialize<string>(cin);
		int numCarpets = LeetCodeIO::deserialize<int>(cin);
		int carpetLen = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minimumWhiteTiles(floor, numCarpets, carpetLen);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
