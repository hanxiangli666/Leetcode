// Created by James at 2026/12/05 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/word-search/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    int m, n;

    // can word[k..] be matched starting from cell (i, j)?
    bool dfs(vector<vector<char>>& board, const string& word, int i, int j, int k) {
        if (k == (int)word.size()) return true;
        if (i < 0 || j < 0 || i >= m || j >= n) return false;
        if (board[i][j] != word[k]) return false;
        char saved = board[i][j];
        board[i][j] = '#';  // mark as used on the current path
        bool found = dfs(board, word, i + 1, j, k + 1) || dfs(board, word, i - 1, j, k + 1) ||
                     dfs(board, word, i, j + 1, k + 1) || dfs(board, word, i, j - 1, k + 1);
        board[i][j] = saved;  // undo the choice
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, string word) {
        m = board.size();
        n = board[0].size();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (dfs(board, word, i, j, 0)) return true;
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<char>> board = LeetCodeIO::deserialize<vector<vector<char>>>(cin);
		string word = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.exist(board, word);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
