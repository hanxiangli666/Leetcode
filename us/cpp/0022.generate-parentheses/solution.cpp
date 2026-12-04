// Created by James at 2026/12/04 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/generate-parentheses/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 回溯：逐位放括号，左括号还有剩余就能放 "("，右括号剩余比左括号多才能放 ")"。
class Solution {
    vector<string> res;
    string path;
    void backtrack(int left, int right) {  // left / right：还剩几个左 / 右括号没用
        if (left == 0 && right == 0) {
            res.push_back(path);
            return;
        }
        if (left > 0) {
            path.push_back('(');
            backtrack(left - 1, right);
            path.pop_back();
        }
        if (right > left) {
            path.push_back(')');
            backtrack(left, right - 1);
            path.pop_back();
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        backtrack(n, n);
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.generateParenthesis(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
