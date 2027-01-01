// Created by James at 2027/01/01 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/jump-game-v/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxJumps(vector<int>& arr, int d) {
        int n = arr.size();
        // 只能往低处跳，所以从矮到高算，轮到某个位置时它能跳到的地方都算好了
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return arr[a] < arr[b]; });
        // dp[i]：从 i 出发最多能到几个位置，自己算一个
        vector<int> dp(n, 1);
        int ans = 1;
        for (int i : order) {
            for (int dir : {-1, 1}) {
                for (int x = 1; x <= d; x++) {
                    int j = i + dir * x;
                    // 出界，或者碰到不比自己矮的，这个方向后面都过不去
                    if (j < 0 || j >= n || arr[j] >= arr[i]) break;
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> arr = LeetCodeIO::deserialize<vector<int>>(cin);
		int d = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxJumps(arr, d);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
