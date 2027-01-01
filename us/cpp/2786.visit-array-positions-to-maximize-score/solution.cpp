// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/visit-array-positions-to-maximize-score/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long maxScore(vector<int>& nums, int x) {
        // best[0]：最后停在偶数上的最高分；best[1]：最后停在奇数上的最高分
        // 一开始就站在位置 0，nums[0] 必须拿；要换奇偶，就先扣掉 x
        long long best[2];
        best[nums[0] % 2] = nums[0];
        best[1 - nums[0] % 2] = (long long)nums[0] - x;
        for (int i = 1; i < (int)nums.size(); i++) {
            int p = nums[i] % 2;
            // 从同奇偶的位置过来不扣分，从不同奇偶的位置过来扣 x
            best[p] = max(best[p], best[1 - p] - x) + nums[i];
        }
        return max(best[0], best[1]);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int x = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxScore(nums, x);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
