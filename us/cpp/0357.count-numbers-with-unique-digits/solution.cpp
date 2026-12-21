// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-numbers-with-unique-digits/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 按位数分别计数：首位 9 种选择，后面每位依次有 9、8、7… 种
    int countNumbersWithUniqueDigits(int n) {
        int total = 1;  // 数字 0
        int ways = 9;   // 当前位数下，各位都不同的数有多少个
        for (int len = 1; len <= n; len++) {
            // 第 len 位能选的数：10 个数字去掉前面用过的 len-1 个
            if (len > 1) ways *= 10 - (len - 1);
            total += ways;
        }
        return total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countNumbersWithUniqueDigits(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
