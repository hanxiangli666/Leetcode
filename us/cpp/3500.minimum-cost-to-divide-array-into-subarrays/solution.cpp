// Created by James at 2026/12/18 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pn(n + 1, 0), pc(n + 1, 0);
        for (int i = 0; i < n; i++) {
            pn[i + 1] = pn[i] + nums[i];
            pc[i + 1] = pc[i] + cost[i];
        }
        // k * i 这一项拆开：每开一段，后面所有 cost 都多付一次 k
        // f[l] = 从下标 l 开始切到末尾的最小代价
        vector<long long> f(n + 1, LLONG_MAX);
        f[n] = 0;
        for (int l = n - 1; l >= 0; l--) {
            long long extra = (long long)k * (pc[n] - pc[l]);
            for (int r = l; r < n; r++) {
                long long v = pn[r + 1] * (pc[r + 1] - pc[l]) + extra + f[r + 1];
                f[l] = min(f[l], v);
            }
        }
        return f[0];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> cost = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.minimumCost(nums, cost, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
