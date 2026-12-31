// Created by James at 2026/12/31 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/jump-game-vii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        // dp[i]：能不能跳到 i
        vector<char> dp(n, 0);
        dp[0] = 1;
        // cnt：能一步跳到 i 的范围 [i-maxJump, i-minJump] 里，有几个位置到得了
        int cnt = 0;
        for (int i = 1; i < n; i++) {
            if (i >= minJump) cnt += dp[i - minJump];
            if (i > maxJump) cnt -= dp[i - maxJump - 1];
            dp[i] = s[i] == '0' && cnt > 0;
        }
        return dp[n - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string s = LeetCodeIO::deserialize<string>(cin);
		int minJump = LeetCodeIO::deserialize<int>(cin);
		int maxJump = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.canReach(s, minJump, maxJump);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
