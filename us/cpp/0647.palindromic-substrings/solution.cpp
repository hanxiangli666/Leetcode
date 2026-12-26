// Created by James at 2026/12/26 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/palindromic-substrings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countSubstrings(string s) {
        int n = s.size(), count = 0;
        // 从每个中心往两边扩，每扩成功一次就多一个回文子串。
        for (int c = 0; c < n; ++c) {
            count += expand(s, c, c);      // 长度为奇数，中心是一个字符
            count += expand(s, c, c + 1);  // 长度为偶数，中心是两个字符
        }
        return count;
    }

private:
    int expand(const string& s, int l, int r) {
        int found = 0;
        while (l >= 0 && r < (int)s.size() && s[l] == s[r]) {
            ++found;
            --l;
            ++r;
        }
        return found;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.countSubstrings(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
