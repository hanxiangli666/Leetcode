// Created by James at 2026/12/30 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/decode-ways-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    // 一个字符单独解码有几种
    int one(char c) {
        if (c == '*') return 9;
        return c != '0';
    }

    // 两个字符合起来解码有几种
    int two(char p, char c) {
        if (p == '*' && c == '*') return 15;        // 11-19 和 21-26
        if (p == '*') return c <= '6' ? 2 : 1;      // 十位可以是 1 或 2；个位超过 6 时只能是 1
        if (c == '*') return p == '1' ? 9 : (p == '2' ? 6 : 0);
        int v = (p - '0') * 10 + (c - '0');
        return v >= 10 && v <= 26;
    }

public:
    int numDecodings(string s) {
        const long long MOD = 1e9 + 7;
        long long prev2 = 0, prev1 = 1;
        for (int i = 0; i < (int)s.size(); i++) {
            long long cur = prev1 * one(s[i]);
            if (i > 0) cur += prev2 * two(s[i - 1], s[i]);
            prev2 = prev1;
            prev1 = cur % MOD;
        }
        return (int)prev1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.numDecodings(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
