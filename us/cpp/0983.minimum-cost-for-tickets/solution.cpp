// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-cost-for-tickets/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int n = days.size();
        const int span[3] = {1, 7, 30};
        // dp[i]：前 i 个出行日都有票，最少花多少钱。
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int today = days[i - 1];
            for (int t = 0; t < 3; ++t) {
                // 最后一张票正好用到今天，它管住 today-span+1 到 today，往前数到第一个管不到的出行日。
                int j = i - 1;
                while (j > 0 && days[j - 1] > today - span[t]) --j;
                dp[i] = min(dp[i], dp[j] + costs[t]);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> days = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> costs = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.mincostTickets(days, costs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
