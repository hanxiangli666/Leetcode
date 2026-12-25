// Created by James at 2026/12/25 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-profit-in-job-scheduling/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<array<int, 3>> jobs(n);
        for (int i = 0; i < n; ++i) jobs[i] = {endTime[i], startTime[i], profit[i]};
        sort(jobs.begin(), jobs.end());
        vector<int> ends(n);
        for (int i = 0; i < n; ++i) ends[i] = jobs[i][0];
        // dp[i]：只考虑按结束时间排序的前 i 份工作，最多赚多少。
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            auto [end, start, gain] = jobs[i - 1];
            // 结束时间 <= start 的工作有 k 份，都能和这份一起做。
            int k = upper_bound(ends.begin(), ends.end(), start) - ends.begin();
            dp[i] = max(dp[i - 1], dp[k] + gain);
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> startTime = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> endTime = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> profit = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.jobScheduling(startTime, endTime, profit);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
