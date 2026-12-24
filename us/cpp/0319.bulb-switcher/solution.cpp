// Created by James at 2026/12/24 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/bulb-switcher/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 第 k 个灯泡在第 i 轮被按，当且仅当 i 是 k 的约数
    // 约数总是成对出现，只有完全平方数的约数个数是奇数，最后亮着
    // 所以答案就是 1..n 里完全平方数的个数
    int bulbSwitch(int n) {
        return (int)sqrt((double)n);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.bulbSwitch(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
