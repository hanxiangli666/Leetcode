// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-earnings-from-taxi/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long maxTaxiEarnings(int n, vector<vector<int>>& rides) {
        // byEnd[p]：所有在 p 点下车的订单
        vector<vector<int>> byEnd(n + 1);
        for (int i = 0; i < (int)rides.size(); i++) byEnd[rides[i][1]].push_back(i);

        // dp[p]：车开到 p 点时最多赚多少
        vector<long long> dp(n + 1, 0);
        for (int p = 1; p <= n; p++) {
            dp[p] = dp[p - 1];  // 空车开过来
            for (int i : byEnd[p]) {
                int start = rides[i][0], tip = rides[i][2];
                dp[p] = max(dp[p], dp[start] + p - start + tip);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> rides = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.maxTaxiEarnings(n, rides);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
