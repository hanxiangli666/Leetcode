// Created by James at 2026/12/19 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string cur;
        for (auto& w : words) {
            cur += w;
            if (cur.size() == s.size()) return cur == s;
            if (cur.size() > s.size()) return false;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		vector<string> words = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.isPrefixString(s, words);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
