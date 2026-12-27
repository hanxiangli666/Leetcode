// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/wiggle-subsequence/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        // up：最后一步是上升时，摆动序列的最大长度；down：最后一步是下降时。
        int up = 1, down = 1;
        for (int i = 1; i < (int)nums.size(); ++i) {
            if (nums[i] > nums[i - 1]) {
                up = down + 1;    // 这一步上升，只能接在「上一步下降」后面
            } else if (nums[i] < nums[i - 1]) {
                down = up + 1;    // 这一步下降，只能接在「上一步上升」后面
            }
            // 相等时没有摆动，两个值都不变。
        }
        return max(up, down);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.wiggleMaxLength(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
