// Created by James at 2027/01/01 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/allocate-mailboxes/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minDistance(vector<int>& houses, int k) {
        sort(houses.begin(), houses.end());
        int n = houses.size();
        // cost[i][j]：第 i 到第 j 栋房子共用一个邮筒的最小总距离，邮筒放在中间那栋最省
        vector<vector<int>> cost(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            for (int j = i + 1; j < n; j++) {
                // 最外面两栋到邮筒的距离加起来，正好是它们之间的距离
                cost[i][j] = cost[i + 1][j - 1] + houses[j] - houses[i];
            }
        }
        const int INF = 1e9;
        // dp[c][i]：前 i 栋房子用 c 个邮筒的最小总距离
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int c = 1; c <= k; c++) {
            for (int i = 1; i <= n; i++) {
                // 最后一个邮筒管第 j 到第 i-1 栋（下标从 0 开始）
                for (int j = 0; j < i; j++) {
                    dp[c][i] = min(dp[c][i], dp[c - 1][j] + cost[j][i - 1]);
                }
            }
        }
        return dp[k][n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> houses = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minDistance(houses, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
