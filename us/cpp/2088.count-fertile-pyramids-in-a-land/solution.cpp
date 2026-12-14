// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-fertile-pyramids-in-a-land/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    // 统计正金字塔：自底向上，height[c] 表示以当前格为塔尖时，最多还能往下扩几层
    int countUpright(const vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), total = 0;
        vector<int> below(n, 0);
        for (int r = m - 1; r >= 0; --r) {
            vector<int> height(n, 0);
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) {
                    height[c] = -1; // 贫瘠格不能做塔尖
                } else if (r + 1 < m && c > 0 && c + 1 < n) {
                    // 左下、正下、右下三座塔里最矮的决定能扩几层
                    height[c] = max(0, min({below[c - 1], below[c], below[c + 1]}) + 1);
                    total += height[c];
                }
            }
            below = height;
        }
        return total;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int total = countUpright(grid);
        reverse(grid.begin(), grid.end()); // 上下翻转后，倒金字塔变成正金字塔
        return total + countUpright(grid);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.countPyramids(grid);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
