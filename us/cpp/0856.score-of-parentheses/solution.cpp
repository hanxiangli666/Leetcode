// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/score-of-parentheses/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 栈里存每一层已经攒到的分数：左括号开新层，右括号结算本层并加到外层。
class Solution {
public:
    int scoreOfParentheses(string s) {
        vector<int> st{0};
        for (char c : s) {
            if (c == '(') {
                st.push_back(0);
            } else {
                int inner = st.back();
                st.pop_back();
                st.back() += max(1, 2 * inner);
            }
        }
        return st.back();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.scoreOfParentheses(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
