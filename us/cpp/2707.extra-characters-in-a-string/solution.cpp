// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/extra-characters-in-a-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minExtraChar(string s, vector<string>& dictionary) {
        int n = s.size();
        // dp[i]：前 i 个字符最少剩几个
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            // 第 i 个字符不用，剩下的多一个
            dp[i] = dp[i - 1] + 1;
            for (auto& w : dictionary) {
                int len = w.size();
                // 结尾正好是某个单词，这一段一个都不剩
                if (len <= i && s.compare(i - len, len, w) == 0) dp[i] = min(dp[i], dp[i - len]);
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		vector<string> dictionary = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.minExtraChar(s, dictionary);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
