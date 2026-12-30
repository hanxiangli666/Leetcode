// Created by James at 2026/12/30 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-value-of-k-coins-from-piles/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        // dp[j]：看过的这几堆里一共拿 j 枚的最大总值
        vector<int> dp(k + 1, 0);
        int total = 0;
        for (auto& pile : piles) {
            total = min(total + (int)pile.size(), k);
            // j 从大到小，保证每一堆只决定一次
            for (int j = total; j >= 1; j--) {
                int sum = 0;
                // 这一堆拿最上面的 t 枚
                for (int t = 1; t <= min((int)pile.size(), j); t++) {
                    sum += pile[t - 1];
                    dp[j] = max(dp[j], dp[j - t] + sum);
                }
            }
        }
        return dp[k];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<vector<int>> piles = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.maxValueOfCoins(piles, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
