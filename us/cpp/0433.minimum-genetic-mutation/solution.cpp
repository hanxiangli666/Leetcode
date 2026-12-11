// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-genetic-mutation/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// BFS：每个基因串逐位换成另外 3 种字母，只走 bank 里出现过且没访问过的串。
class Solution {
public:
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        unordered_set<string> valid(bank.begin(), bank.end());
        if (!valid.count(endGene)) return startGene == endGene ? 0 : -1;

        unordered_set<string> seen{startGene};
        queue<string> q;
        q.push(startGene);
        for (int step = 0; !q.empty(); step++) {
            for (int sz = q.size(); sz > 0; sz--) {
                string cur = q.front();
                q.pop();
                if (cur == endGene) return step;
                for (int i = 0; i < 8; i++) {
                    char old = cur[i];
                    for (char c : string("ACGT")) {
                        if (c == old) continue;
                        cur[i] = c;
                        if (valid.count(cur) && seen.insert(cur).second) q.push(cur);
                    }
                    cur[i] = old;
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
		string startGene = LeetCodeIO::deserialize<string>(cin);
		string endGene = LeetCodeIO::deserialize<string>(cin);
		vector<string> bank = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.minMutation(startGene, endGene, bank);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
