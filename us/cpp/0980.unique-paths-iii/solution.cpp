// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/unique-paths-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 从起点回溯，走到终点时所有非障碍格都必须走过
    int uniquePathsIII(vector<vector<int>>& grid) {
        int sr = 0, sc = 0, remain = 0;
        for (int r = 0; r < (int)grid.size(); r++) {
            for (int c = 0; c < (int)grid[0].size(); c++) {
                if (grid[r][c] != -1) remain++;
                if (grid[r][c] == 1) sr = r, sc = c;
            }
        }
        return dfs(grid, sr, sc, remain);
    }

private:
    // remain：包括当前格在内，还有多少格没走
    int dfs(vector<vector<int>>& grid, int r, int c, int remain) {
        if (r < 0 || r >= (int)grid.size() || c < 0 || c >= (int)grid[0].size()) return 0;
        if (grid[r][c] == -1) return 0;
        if (grid[r][c] == 2) return remain == 1;
        int old = grid[r][c];
        grid[r][c] = -1;  // 走过的格子临时当成障碍
        int count = dfs(grid, r + 1, c, remain - 1) + dfs(grid, r - 1, c, remain - 1)
                  + dfs(grid, r, c + 1, remain - 1) + dfs(grid, r, c - 1, remain - 1);
        grid[r][c] = old;
        return count;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.uniquePathsIII(grid);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
