// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 贪心：被替换的那个数可以取 ±10^5，符号总能配成正的，
// 所以只要在剩下的数里挑绝对值最大的两个，再乘 10^5。
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long first = 0, second = 0;  // 绝对值最大、第二大
        for (int x : nums) {
            long long a = abs(x);
            if (a > first) {
                second = first;
                first = a;
            } else if (a > second) {
                second = a;
            }
        }
        return first * second * 100000LL;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxProduct(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
