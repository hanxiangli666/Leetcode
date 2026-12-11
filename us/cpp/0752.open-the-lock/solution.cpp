// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/open-the-lock/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// BFS：每个状态 8 个邻居（4 位各上下拨一次），层数即步数。
// 起点本身是死锁就直接 -1。
class Solution {
public:
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> dead(deadends.begin(), deadends.end());
        if (dead.count("0000")) return -1;
        unordered_set<string> seen{"0000"};
        queue<string> q;
        q.push("0000");
        for (int step = 0; !q.empty(); step++) {
            for (int sz = q.size(); sz > 0; sz--) {
                string cur = q.front();
                q.pop();
                if (cur == target) return step;
                for (int i = 0; i < 4; i++) {
                    for (int d : {1, 9}) {
                        string nxt = cur;
                        nxt[i] = (nxt[i] - '0' + d) % 10 + '0';
                        if (dead.count(nxt) || seen.count(nxt)) continue;
                        seen.insert(nxt);
                        q.push(nxt);
                    }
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
		vector<string> deadends = LeetCodeIO::deserialize<vector<string>>(cin);
		string target = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.openLock(deadends, target);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
