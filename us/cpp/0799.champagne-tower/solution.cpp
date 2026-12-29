// Created by James at 2026/12/29 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/champagne-tower/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    double champagneTower(int poured, int query_row, int query_glass) {
        // row[g]：流进当前这一层第 g 个杯子的总量（包含会溢出去的）
        vector<double> row = {(double)poured};
        for (int r = 0; r < query_row; r++) {
            vector<double> next(r + 2, 0.0);
            for (int g = 0; g <= r; g++) {
                double extra = row[g] - 1.0;  // 装满 1 杯后多出来的
                if (extra <= 0) continue;
                next[g] += extra / 2;         // 左下和右下各分一半
                next[g + 1] += extra / 2;
            }
            row = next;
        }
        return min(1.0, row[query_glass]);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int poured = LeetCodeIO::deserialize<int>(cin);
		int query_row = LeetCodeIO::deserialize<int>(cin);
		int query_glass = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.champagneTower(poured, query_row, query_glass);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
