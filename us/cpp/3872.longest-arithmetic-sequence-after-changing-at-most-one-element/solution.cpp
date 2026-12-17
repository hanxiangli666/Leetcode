// Created by James at 2026/12/17 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        // L[i]: longest arithmetic run ending at i; R[i]: starting at i
        vector<int> L(n, 1), R(n, 1);
        for (int i = 1; i < n; i++)
            L[i] = (i >= 2 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? L[i - 1] + 1 : 2;
        for (int i = n - 2; i >= 0; i--)
            R[i] = (i + 2 < n && nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? R[i + 1] + 1 : 2;
        int ans = 0;
        // change the element right after a run (or before it)
        for (int i = 0; i < n; i++) ans = max(ans, min(n, max(L[i], R[i]) + 1));
        // change nums[i] so that it bridges the left and right runs
        for (int i = 1; i + 1 < n; i++) {
            int gap = nums[i + 1] - nums[i - 1];
            if (gap % 2) continue;
            int d = gap / 2;
            int left = (i >= 2 && nums[i - 1] - nums[i - 2] == d) ? L[i - 1] : 1;
            int right = (i + 2 < n && nums[i + 2] - nums[i + 1] == d) ? R[i + 1] : 1;
            ans = max(ans, left + 1 + right);
        }
        return ans;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.longestArithmetic(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
