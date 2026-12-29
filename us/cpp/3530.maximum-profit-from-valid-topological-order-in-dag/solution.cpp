// Created by James at 2026/12/29 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // need[v]：处理 v 之前必须先处理完的点（二进制每一位代表一个点）
        vector<int> need(n, 0);
        for (auto& e : edges) need[e[1]] |= 1 << e[0];

        // dp[done]：已经处理完 done 这些点时的最大利润，-1 表示凑不出这种状态
        vector<int> dp(1 << n, -1);
        dp[0] = 0;
        for (int done = 0; done < (1 << n); done++) {
            if (dp[done] < 0) continue;
            int pos = __builtin_popcount(done) + 1;  // 下一个点排第几位
            for (int v = 0; v < n; v++) {
                if (done >> v & 1) continue;
                if ((need[v] & done) != need[v]) continue;  // 前置点还没处理完
                int next = done | 1 << v;
                dp[next] = max(dp[next], dp[done] + score[v] * pos);
            }
        }
        return dp[(1 << n) - 1];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		int n = LeetCodeIO::deserialize<int>(cin);
		vector<vector<int>> edges = LeetCodeIO::deserialize<vector<vector<int>>>(cin);
		vector<int> score = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.maxProfit(n, edges, score);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
