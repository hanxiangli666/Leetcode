// Created by James at 2026/12/30 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/decode-ways/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int numDecodings(string s) {
        // prev2：到前前一位为止的方法数；prev1：到前一位为止的方法数
        // 中间结果可能比最终答案大，用无符号数避免溢出报错
        unsigned long long prev2 = 0, prev1 = 1;
        for (int i = 0; i < (int)s.size(); i++) {
            unsigned long long cur = 0;
            // 这一位单独解码：'0' 不行
            if (s[i] != '0') cur += prev1;
            // 和前一位合起来解码：必须在 10 到 26 之间
            if (i > 0) {
                int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
                if (two >= 10 && two <= 26) cur += prev2;
            }
            prev2 = prev1;
            prev1 = cur;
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
