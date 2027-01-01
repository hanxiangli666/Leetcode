// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-number-of-texts/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int countTexts(string pressedKeys) {
        const int MOD = 1e9 + 7;
        int n = pressedKeys.size();
        // dp[i]：前 i 次按键能还原出多少种短信
        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            char key = pressedKeys[i - 1];
            // 7 和 9 上有 4 个字母，其余按键只有 3 个
            int most = (key == '7' || key == '9') ? 4 : 3;
            long long ways = 0;
            // 最后一个字母用了 len 次按键，这 len 次必须是同一个键
            for (int len = 1; len <= most && len <= i && pressedKeys[i - len] == key; len++) {
                ways += dp[i - len];
            }
            dp[i] = ways % MOD;
        }
        return dp[n];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string pressedKeys = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.countTexts(pressedKeys);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
