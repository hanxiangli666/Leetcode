// Created by James at 2026/12/23 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/freedom-trail/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // dp[i]：拼完 key 的前几个字符后，ring[i] 停在 12 点方向的最少转动步数
    int findRotateSteps(string ring, string key) {
        int n = ring.size();
        const int INF = INT_MAX / 2;
        vector<int> dp(n, INF);
        dp[0] = 0;  // 一开始 ring[0] 在 12 点方向
        for (char c : key) {
            vector<int> next(n, INF);
            for (int i = 0; i < n; i++) {
                if (ring[i] != c) continue;
                for (int from = 0; from < n; from++) {
                    if (dp[from] == INF) continue;
                    int d = abs(i - from);
                    // 顺时针、逆时针取近的那边
                    next[i] = min(next[i], dp[from] + min(d, n - d));
                }
            }
            dp = next;
        }
        // 每个字符还要按一次按钮
        return *min_element(dp.begin(), dp.end()) + (int)key.size();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string ring = LeetCodeIO::deserialize<string>(cin);
		string key = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.findRotateSteps(ring, key);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
