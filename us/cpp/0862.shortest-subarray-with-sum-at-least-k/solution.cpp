// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 前缀和 + 单调队列：队里前缀和递增。队头够减出 k 就结算并弹掉（再往后只会更长），
// 队尾比当前前缀和大就弹掉（当前更靠后又更小，是更好的起点）。
class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        deque<int> q;
        int best = n + 1;
        for (int i = 0; i <= n; i++) {
            while (!q.empty() && pre[i] - pre[q.front()] >= k) {
                best = min(best, i - q.front());
                q.pop_front();
            }
            while (!q.empty() && pre[q.back()] >= pre[i]) q.pop_back();
            q.push_back(i);
        }
        return best == n + 1 ? -1 : best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.shortestSubarray(nums, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
