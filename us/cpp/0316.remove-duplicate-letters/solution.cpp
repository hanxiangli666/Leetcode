// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/remove-duplicate-letters/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 单调栈：栈顶比当前字母大、而且后面还会再出现，就先弹掉，等后面再放。
class Solution {
public:
    string removeDuplicateLetters(string s) {
        int remain[26] = {0};
        bool inStack[26] = {false};
        for (char c : s) remain[c - 'a']++;
        string st;
        for (char c : s) {
            remain[c - 'a']--;
            if (inStack[c - 'a']) continue;
            while (!st.empty() && st.back() > c && remain[st.back() - 'a'] > 0) {
                inStack[st.back() - 'a'] = false;
                st.pop_back();
            }
            st.push_back(c);
            inStack[c - 'a'] = true;
        }
        return st;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.removeDuplicateLetters(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
