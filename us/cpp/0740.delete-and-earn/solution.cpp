// Created by James at 2026/12/26 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/delete-and-earn/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        // 选了 x 就会把所有 x 都拿到手，所以先按数值把点数加起来。
        vector<int> sum(mx + 1, 0);
        for (int x : nums) sum[x] += x;
        // 相邻的数值不能同时选，就是打家劫舍。
        // skip：不选上一个数值时的最多点数；take：选了上一个数值时的最多点数。
        int skip = 0, take = 0;
        for (int x = 1; x <= mx; ++x) {
            int newTake = skip + sum[x];
            skip = max(skip, take);
            take = newTake;
        }
        return max(skip, take);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.deleteAndEarn(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
