// Created by James at 2026/12/05 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/nearest-exit-from-entrance-in-maze/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        int m = maze.size(), n = maze[0].size();
        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        queue<pair<int, int>> q;
        q.push({entrance[0], entrance[1]});
        maze[entrance[0]][entrance[1]] = '+';  // mark visited
        int steps = 0;
        while (!q.empty()) {
            int sz = q.size();
            steps++;
            for (int t = 0; t < sz; t++) {
                auto [r, c] = q.front();
                q.pop();
                for (auto& d : dirs) {
                    int nr = r + d[0], nc = c + d[1];
                    if (nr < 0 || nc < 0 || nr >= m || nc >= n || maze[nr][nc] == '+') continue;
                    // the entrance itself never reaches here, so any border cell is a real exit
                    if (nr == 0 || nc == 0 || nr == m - 1 || nc == n - 1) return steps;
                    maze[nr][nc] = '+';
                    q.push({nr, nc});
                }
            }
        }
        return -1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<char>> maze = LeetCodeIO::deserialize<vector<vector<char>>>(cin);
		vector<int> entrance = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.nearestExit(maze, entrance);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
