// Created by James at 2026/12/23 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/super-egg-drop/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // 反过来想：dp[e] 表示 e 个鸡蛋扔 moves 次，最多能测出多少层
    int superEggDrop(int k, int n) {
        vector<int> dp(k + 1, 0);
        int moves = 0;
        while (dp[k] < n) {
            moves++;
            // 碎了测楼下 dp[e-1] 层，没碎测楼上 dp[e] 层，再加当前这一层
            // e 从大到小，保证用到的都是上一次的值
            for (int e = k; e >= 1; e--) dp[e] += dp[e - 1] + 1;
        }
        return moves;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int k = LeetCodeIO::deserialize<int>(cin);
		int n = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.superEggDrop(k, n);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
