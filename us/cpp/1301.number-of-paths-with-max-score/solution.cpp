// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-paths-with-max-score/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> pathsWithMaxScore(vector<string>& board) {
        const int MOD = 1e9 + 7;
        int n = board.size();
        // score：从 S 走到这一格的最高分，-1 表示走不到；ways：拿到最高分的走法数
        // 多留一行一列当边界
        vector<vector<int>> score(n + 1, vector<int>(n + 1, -1));
        vector<vector<int>> ways(n + 1, vector<int>(n + 1, 0));
        score[n - 1][n - 1] = 0;
        ways[n - 1][n - 1] = 1;

        for (int i = n - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (board[i][j] == 'X' || board[i][j] == 'S') continue;
                int best = max({score[i + 1][j], score[i][j + 1], score[i + 1][j + 1]});
                if (best < 0) continue;

                // 几个来路同样是最高分时，走法数要加起来
                long long cnt = 0;
                if (score[i + 1][j] == best) cnt += ways[i + 1][j];
                if (score[i][j + 1] == best) cnt += ways[i][j + 1];
                if (score[i + 1][j + 1] == best) cnt += ways[i + 1][j + 1];

                score[i][j] = best + (board[i][j] == 'E' ? 0 : board[i][j] - '0');
                ways[i][j] = cnt % MOD;
            }
        }
        if (score[0][0] < 0) return {0, 0};
        return {score[0][0], ways[0][0]};
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> board = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.pathsWithMaxScore(board);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
