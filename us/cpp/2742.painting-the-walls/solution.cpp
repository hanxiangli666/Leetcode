// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/painting-the-walls/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        int n = cost.size();
        const int INF = 1e9;
        // 请付费工人刷第 i 面墙，他忙的 time[i] 个单位时间里免费工人能刷 time[i] 面，
        // 所以花 cost[i] 一共解决 time[i] + 1 面墙
        // dp[j]：至少解决 j 面墙的最少花费
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            // 每面墙只能付费刷一次，从大到小算
            for (int j = n; j >= 1; j--) {
                // 解决得比需要的多也没关系，按 0 算
                dp[j] = min(dp[j], dp[max(0, j - time[i] - 1)] + cost[i]);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> cost = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> time = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.paintWalls(cost, time);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
