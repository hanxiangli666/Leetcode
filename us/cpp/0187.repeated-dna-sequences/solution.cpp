// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/repeated-dna-sequences/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 滑动窗口 + 滚动哈希（Rabin-Karp）：每个字母占 2 位，长度 10 的窗口正好是一个 20 位整数。
// 只在某个编码第二次出现时收进答案，出现三次、四次都不会重复收。
class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        const int L = 10, MASK = (1 << (2 * L)) - 1;
        auto code = [](char c) {
            return c == 'A' ? 0 : c == 'C' ? 1 : c == 'G' ? 2 : 3;
        };
        unordered_map<int, int> count;  // 窗口编码 -> 出现次数
        vector<string> res;
        int window = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            window = ((window << 2) | code(s[i])) & MASK;  // 右边进一个，最左边自动移出
            if (i >= L - 1 && ++count[window] == 2) {
                res.push_back(s.substr(i - L + 1, L));
            }
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.findRepeatedDnaSequences(s);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
