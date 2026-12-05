// Created by James at 2026/12/05 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/shortest-path-in-binary-matrix/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
        queue<pair<int, int>> q;
        q.push({0, 0});
        grid[0][0] = 1;  // mark visited
        int len = 1;     // path length counts cells, so the start cell is length 1
        while (!q.empty()) {
            int sz = q.size();
            for (int t = 0; t < sz; t++) {
                auto [r, c] = q.front();
                q.pop();
                if (r == n - 1 && c == n - 1) return len;
                for (int dr = -1; dr <= 1; dr++)
                    for (int dc = -1; dc <= 1; dc++) {
                        int nr = r + dr, nc = c + dc;
                        if (nr < 0 || nc < 0 || nr >= n || nc >= n || grid[nr][nc] != 0) continue;
                        grid[nr][nc] = 1;
                        q.push({nr, nc});
                    }
            }
            len++;
        }
        return -1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> grid = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.shortestPathBinaryMatrix(grid);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
