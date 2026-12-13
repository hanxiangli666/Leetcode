// Created by James at 2026/12/13 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 滑动窗口 + 两个单调队列：一个队头是窗口最大值，一个队头是最小值，差超限就缩左边。
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        deque<int> maxQ, minQ;
        int left = 0, best = 0;
        for (int right = 0; right < (int)nums.size(); right++) {
            while (!maxQ.empty() && nums[maxQ.back()] < nums[right]) maxQ.pop_back();
            while (!minQ.empty() && nums[minQ.back()] > nums[right]) minQ.pop_back();
            maxQ.push_back(right);
            minQ.push_back(right);
            while (nums[maxQ.front()] - nums[minQ.front()] > limit) {
                if (maxQ.front() == left) maxQ.pop_front();
                if (minQ.front() == left) minQ.pop_front();
                left++;
            }
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int limit = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.longestSubarray(nums, limit);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
