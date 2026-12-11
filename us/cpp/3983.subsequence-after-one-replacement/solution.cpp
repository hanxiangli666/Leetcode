// Created by James at 2026/11/07 10:48
// leetgo: 1.5.2
// https://leetcode.com/problems/subsequence-after-one-replacement/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 前后缀贪心：pre[i] = s[0..i) 贪心匹配后在 t 中用到的下一个位置；
// suf[i] = s[i..) 从右往左贪心匹配时最左的起点。替换 s[i] 时，只要
// pre[i] < suf[i+1]，中间就至少留出一个 t 字符给被替换的位置。
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        vector<int> pre(n + 1, m + 1);
        pre[0] = 0;
        for (int i = 0, j = 0; i < n; i++, j++) {
            while (j < m && t[j] != s[i]) j++;
            if (j == m) break;
            pre[i + 1] = j + 1;
        }
        if (pre[n] <= m) return true;

        vector<int> suf(n + 1, -1);
        suf[n] = m;
        for (int i = n - 1, j = m - 1; i >= 0; i--, j--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
        }

        for (int i = 0; i < n; i++) {
            if (pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		string t = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.canMakeSubsequence(s, t);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
