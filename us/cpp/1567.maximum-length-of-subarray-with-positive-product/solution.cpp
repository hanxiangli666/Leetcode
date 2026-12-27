// Created by James at 2026/12/27 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-length-of-subarray-with-positive-product/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int getMaxLen(vector<int>& nums) {
        // pos：以当前数结尾、乘积为正的最长长度；neg：乘积为负的最长长度。0 表示没有。
        int pos = 0, neg = 0, best = 0;
        for (int x : nums) {
            if (x == 0) {
                pos = neg = 0;  // 碰到 0 就断开，重新开始
            } else if (x > 0) {
                ++pos;
                neg = neg > 0 ? neg + 1 : 0;  // 前面没有负的一段，乘正数也变不出负的
            } else {
                // 乘上负数，正负互换。
                int newPos = neg > 0 ? neg + 1 : 0;
                neg = pos + 1;
                pos = newPos;
            }
            best = max(best, pos);
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.getMaxLen(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
