// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/best-team-with-no-conflicts/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int bestTeamScore(vector<int>& scores, vector<int>& ages) {
        int n = scores.size();
        vector<pair<int, int>> players(n);  // {年龄, 分数}，年龄相同时分数低的在前
        for (int i = 0; i < n; i++) players[i] = {ages[i], scores[i]};
        sort(players.begin(), players.end());

        // dp[i]：以第 i 个人为队里最后一个人时的最高总分
        vector<int> dp(n);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            dp[i] = players[i].second;
            for (int j = 0; j < i; j++) {
                // 年龄已经从小到大，只要分数也不下降就没有矛盾
                if (players[j].second <= players[i].second) {
                    dp[i] = max(dp[i], dp[j] + players[i].second);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> scores = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> ages = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.bestTeamScore(scores, ages);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
