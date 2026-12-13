// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-add-to-make-parentheses-valid/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// need 记还欠几个右括号；右括号来了却没有欠账，就必须补一个左括号。
class Solution {
public:
    int minAddToMakeValid(string s) {
        int insertLeft = 0, need = 0;
        for (char c : s) {
            if (c == '(') need++;
            else if (need > 0) need--;
            else insertLeft++;
        }
        return insertLeft + need;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.minAddToMakeValid(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
