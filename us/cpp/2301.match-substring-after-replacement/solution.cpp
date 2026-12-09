// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/match-substring-after-replacement/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // can[a][b]: char a in sub may become char b in s. Try every start position.
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};
        for (int c = 0; c < 128; c++) can[c][c] = true;
        for (auto& m : mappings) can[(int)m[0]][(int)m[1]] = true;
        int n = s.size(), m = sub.size();
        for (int i = 0; i + m <= n; i++) {
            int j = 0;
            while (j < m && can[(int)sub[j]][(int)s[i + j]]) j++;
            if (j == m) return true;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		string sub = LeetCodeIO::deserialize<string>(cin);
		vector<vector<char>> mappings = LeetCodeIO::deserialize<vector<vector<char>>>(cin);

		Solution obj;
		auto res = obj.matchReplacement(s, sub, mappings);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
