// Created by James at 2026/12/26 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-arithmetic-subsequence-of-given-difference/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
        // dp[x]：到目前为止，以数值 x 结尾的定差子序列最长有多长。
        unordered_map<int, int> dp;
        int best = 0;
        for (int x : arr) {
            // 前一个数只能是 x - difference，没出现过就是 0。
            auto it = dp.find(x - difference);
            int len = (it == dp.end() ? 0 : it->second) + 1;
            dp[x] = len;
            best = max(best, len);
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);
		int difference = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.longestSubsequence(arr, difference);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
