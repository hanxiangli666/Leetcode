// Created by James at 2026/12/20 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/n-queens/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 逐行放皇后，列和两条对角线各用一个数组标记是否被占
    vector<vector<string>> solveNQueens(int n) {
        board.assign(n, string(n, '.'));
        col.assign(n, false);
        diag1.assign(2 * n, false);
        diag2.assign(2 * n, false);
        backtrack(0, n);
        return res;
    }

private:
    vector<vector<string>> res;
    vector<string> board;
    vector<bool> col, diag1, diag2;

    void backtrack(int row, int n) {
        if (row == n) {
            res.push_back(board);
            return;
        }
        for (int c = 0; c < n; c++) {
            // 主对角线 row-c 恒定，副对角线 row+c 恒定
            if (col[c] || diag1[row - c + n] || diag2[row + c]) continue;
            col[c] = diag1[row - c + n] = diag2[row + c] = true;
            board[row][c] = 'Q';
            backtrack(row + 1, n);
            board[row][c] = '.';
            col[c] = diag1[row - c + n] = diag2[row + c] = false;
        }
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.solveNQueens(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
