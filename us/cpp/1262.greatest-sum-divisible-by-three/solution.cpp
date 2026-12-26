// Created by James at 2026/12/26 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/greatest-sum-divisible-by-three/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxSumDivThree(vector<int>& nums) {
        // dp[r]：从看过的数里挑，总和除以 3 余 r 时最大能是多少；凑不出来记成负无穷。
        const int NEG = INT_MIN / 2;
        vector<int> dp = {0, NEG, NEG};
        for (int x : nums) {
            // 每个数选或不选，用旧的一份来推，避免同一个数用两次。
            vector<int> next = dp;
            for (int r = 0; r < 3; ++r) {
                if (dp[r] < 0) continue;
                int to = (r + x) % 3;
                next[to] = max(next[to], dp[r] + x);
            }
            dp = next;
        }
        return dp[0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxSumDivThree(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
