// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/sliding-puzzle/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// BFS：把 2x3 棋盘压成长度 6 的字符串，0 的位置决定能交换的邻居下标。
class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        const vector<vector<int>> nb = {{1, 3}, {0, 2, 4}, {1, 5}, {0, 4}, {1, 3, 5}, {2, 4}};
        string start;
        for (auto& row : board)
            for (int x : row) start += char('0' + x);
        const string goal = "123450";

        unordered_set<string> seen{start};
        queue<string> q;
        q.push(start);
        for (int step = 0; !q.empty(); step++) {
            for (int sz = q.size(); sz > 0; sz--) {
                string cur = q.front();
                q.pop();
                if (cur == goal) return step;
                int z = cur.find('0');
                for (int j : nb[z]) {
                    string nxt = cur;
                    swap(nxt[z], nxt[j]);
                    if (seen.insert(nxt).second) q.push(nxt);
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
		vector<vector<int>> board = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.slidingPuzzle(board);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
