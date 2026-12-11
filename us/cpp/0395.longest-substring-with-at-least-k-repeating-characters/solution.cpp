// Created by James at 2026/12/11 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-substring-with-at-least-k-repeating-characters/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 滑动窗口 + 枚举窗口内不同字符数 u（1..26）：固定 u 后，窗口满足单调性，
// 记录窗口内出现次数 >= k 的字符数，等于 u 时更新答案。
class Solution {
public:
    int longestSubstring(string s, int k) {
        int n = s.size(), best = 0;
        for (int u = 1; u <= 26; u++) {
            int cnt[26] = {0};
            int kinds = 0, enough = 0;
            for (int l = 0, r = 0; r < n; r++) {
                int c = s[r] - 'a';
                if (cnt[c]++ == 0) kinds++;
                if (cnt[c] == k) enough++;
                while (kinds > u) {
                    int d = s[l++] - 'a';
                    if (cnt[d] == k) enough--;
                    if (--cnt[d] == 0) kinds--;
                }
                if (kinds == u && enough == u) best = max(best, r - l + 1);
            }
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.longestSubstring(s, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
