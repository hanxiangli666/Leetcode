// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 右括号必须两个连着才算一组：遇到 ')' 就看下一个是不是 ')'，不是就补一个。
// open 记还没配上的左括号数，最后每个还差两个右括号。
class Solution {
public:
    int minInsertions(string s) {
        int inserted = 0, open = 0;
        int n = s.size();
        for (int i = 0; i < n; i++) {
            if (s[i] == '(') {
                open++;
                continue;
            }
            if (i + 1 < n && s[i + 1] == ')') i++;
            else inserted++;
            if (open > 0) open--;
            else inserted++;
        }
        return inserted + 2 * open;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.minInsertions(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
