// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-sorted-vowel-strings/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countVowelStrings(int n) {
        // cnt[j]：以第 j 个元音结尾的字符串有几个
        vector<int> cnt(5, 1);
        for (int i = 2; i <= n; i++) {
            // 前一个字母只能是自己或更靠前的，累加起来就是
            for (int j = 1; j < 5; j++) cnt[j] += cnt[j - 1];
        }
        return accumulate(cnt.begin(), cnt.end(), 0);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.countVowelStrings(n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
