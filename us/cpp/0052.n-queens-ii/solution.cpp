// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/n-queens-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 和 51 题同一棵回溯树，只计数，不记录棋盘
    int totalNQueens(int n) {
        return backtrack(n, 0, 0, 0, 0);
    }

private:
    // cols、d1、d2 是当前行里被列、两条对角线占住的位置
    int backtrack(int n, int row, int cols, int d1, int d2) {
        if (row == n) return 1;
        int count = 0;
        int avail = ((1 << n) - 1) & ~(cols | d1 | d2);
        while (avail) {
            int bit = avail & -avail;  // 取最右边的可放位置
            avail ^= bit;
            // 到下一行时，两条对角线分别左移、右移一格
            count += backtrack(n, row + 1, cols | bit, (d1 | bit) << 1, (d2 | bit) >> 1);
        }
        return count;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.totalNQueens(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
