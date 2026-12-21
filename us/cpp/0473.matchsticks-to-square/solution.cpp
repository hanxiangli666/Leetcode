// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/matchsticks-to-square/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 每根火柴选一条边放，四条边都不能超过总长的四分之一
    bool makesquare(vector<int>& matchsticks) {
        int sum = accumulate(matchsticks.begin(), matchsticks.end(), 0);
        if (sum % 4 != 0) return false;
        // 从长到短放，放不下的情况能更早发现
        sort(matchsticks.rbegin(), matchsticks.rend());
        if (matchsticks[0] > sum / 4) return false;
        return backtrack(matchsticks, 0, sum / 4);
    }

private:
    int side[4] = {};

    bool backtrack(const vector<int>& sticks, int i, int target) {
        // 总长正好是 4*target 且没有边超长，放完就一定成功
        if (i == (int)sticks.size()) return true;
        for (int s = 0; s < 4; s++) {
            if (side[s] + sticks[i] > target) continue;
            // 和前面某条边长度相同，放进去结果一样，跳过
            bool same = false;
            for (int t = 0; t < s; t++) same |= side[t] == side[s];
            if (same) continue;
            side[s] += sticks[i];
            if (backtrack(sticks, i + 1, target)) return true;
            side[s] -= sticks[i];
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> matchsticks = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.makesquare(matchsticks);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
