// Created by James at 2026/12/24 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/interleaving-string/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[j]：s1 的前 i 个和 s2 的前 j 个字符，能不能交错拼成 s3 的前 i + j 个字符
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size(), n = s2.size();
        if (m + n != (int)s3.size()) return false;
        vector<bool> dp(n + 1, false);
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                if (i == 0 && j == 0) {
                    dp[j] = true;
                    continue;
                }
                char c = s3[i + j - 1];
                // 最后一个字符要么来自 s1，要么来自 s2
                bool fromS1 = i > 0 && dp[j] && s1[i - 1] == c;
                bool fromS2 = j > 0 && dp[j - 1] && s2[j - 1] == c;
                dp[j] = fromS1 || fromS2;
            }
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s1 = LeetCodeIO::deserialize<string>(cin);
		string s2 = LeetCodeIO::deserialize<string>(cin);
		string s3 = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.isInterleave(s1, s2, s3);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
