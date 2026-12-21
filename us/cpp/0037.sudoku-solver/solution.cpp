// Created by James at 2026/12/21 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/sudoku-solver/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 行、列、宫各用一个 9 位掩码记录已用数字，空格逐个试填
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') {
                    empties.push_back({r, c});
                } else {
                    flip(r, c, board[r][c] - '1');
                }
            }
        }
        backtrack(board, 0);
    }

private:
    int row[9] = {}, col[9] = {}, box[9] = {};
    vector<pair<int, int>> empties;

    // 占用和释放是同一个异或操作
    void flip(int r, int c, int d) {
        row[r] ^= 1 << d;
        col[c] ^= 1 << d;
        box[r / 3 * 3 + c / 3] ^= 1 << d;
    }

    // 返回 true 表示已找到唯一解，立刻停止搜索
    bool backtrack(vector<vector<char>>& board, int k) {
        if (k == (int)empties.size()) return true;
        auto [r, c] = empties[k];
        int used = row[r] | col[c] | box[r / 3 * 3 + c / 3];
        for (int d = 0; d < 9; d++) {
            if (used >> d & 1) continue;
            flip(r, c, d);
            board[r][c] = '1' + d;
            if (backtrack(board, k + 1)) return true;
            board[r][c] = '.';
            flip(r, c, d);
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<char>> board = LeetCodeIO::deserialize<vector<vector<char>>>(cin);

		Solution obj;
		obj.solveSudoku(board);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, board);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
