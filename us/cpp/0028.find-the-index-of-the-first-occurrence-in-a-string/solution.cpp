// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/find-the-index-of-the-first-occurrence-in-a-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// Rabin-Karp：把 needle 和等长窗口都算成一个数，窗口右移时 O(1) 更新；
// 哈希相等再逐字符核对，防止哈希冲突。
class Solution {
public:
    int strStr(string haystack, string needle) {
        const long long BASE = 256, MOD = 1000000007LL;
        int n = haystack.size(), m = needle.size();
        if (m > n) return -1;

        long long highest = 1;  // BASE^(m-1)，移出最左字符时用
        for (int i = 0; i < m - 1; i++) highest = highest * BASE % MOD;

        long long target = 0, window = 0;
        for (char c : needle) target = (target * BASE + c) % MOD;

        for (int i = 0; i < n; i++) {
            if (i >= m) {
                window = (window - haystack[i - m] * highest % MOD + MOD) % MOD;
            }
            window = (window * BASE + haystack[i]) % MOD;
            int start = i - m + 1;
            if (start >= 0 && window == target && haystack.compare(start, m, needle) == 0) {
                return start;
            }
        }
        return -1;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string haystack = LeetCodeIO::deserialize<string>(cin);
		string needle = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.strStr(haystack, needle);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
