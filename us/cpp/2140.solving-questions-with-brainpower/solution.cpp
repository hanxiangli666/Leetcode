// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/solving-questions-with-brainpower/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long mostPoints(vector<vector<int>>& questions) {
        int n = questions.size();
        // dp[i]：从第 i 题开始往后做，最多得多少分
        // 最多 10^5 题、每题 10^5 分，总分能到 10^10，必须用 long long
        vector<long long> dp(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            int next = min(n, i + questions[i][1] + 1);  // 做了第 i 题后，下一道能做的题
            dp[i] = max(dp[i + 1], questions[i][0] + dp[next]);
        }
        return dp[0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> questions = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.mostPoints(questions);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
