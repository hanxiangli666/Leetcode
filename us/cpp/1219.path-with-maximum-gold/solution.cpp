// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/path-with-maximum-gold/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 每个有金子的格子都当一次起点，回溯找收益最大的路径
    int getMaximumGold(vector<vector<int>>& grid) {
        int best = 0;
        for (int r = 0; r < (int)grid.size(); r++) {
            for (int c = 0; c < (int)grid[0].size(); c++) {
                best = max(best, dfs(grid, r, c));
            }
        }
        return best;
    }

private:
    // 返回从 (r, c) 出发能拿到的最多金子
    int dfs(vector<vector<int>>& grid, int r, int c) {
        if (r < 0 || r >= (int)grid.size() || c < 0 || c >= (int)grid[0].size()) return 0;
        if (grid[r][c] == 0) return 0;
        int gold = grid[r][c];
        grid[r][c] = 0;  // 置 0 表示这条路径已经走过
        int next = max({dfs(grid, r + 1, c), dfs(grid, r - 1, c),
                        dfs(grid, r, c + 1), dfs(grid, r, c - 1)});
        grid[r][c] = gold;  // 恢复，别的路径还要用
        return gold + next;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.getMaximumGold(grid);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
