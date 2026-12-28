// Created by James at 2026/12/28 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/minimum-swaps-to-make-sequences-increasing/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    int minSwap(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        // keep / swapped：前面都已递增，当前这一列「不换」/「换」时，最少一共换几次。
        int keep = 0, swapped = 1;
        for (int i = 1; i < n; ++i) {
            int nextKeep = INT_MAX, nextSwapped = INT_MAX;
            // 同一行本来就递增：这一列和上一列要么都不换，要么都换。
            if (nums1[i - 1] < nums1[i] && nums2[i - 1] < nums2[i]) {
                nextKeep = min(nextKeep, keep);
                nextSwapped = min(nextSwapped, swapped + 1);
            }
            // 交叉着看也递增：这一列和上一列可以只换其中一列。
            if (nums1[i - 1] < nums2[i] && nums2[i - 1] < nums1[i]) {
                nextKeep = min(nextKeep, swapped);
                nextSwapped = min(nextSwapped, keep + 1);
            }
            keep = nextKeep;
            swapped = nextSwapped;
        }
        return min(keep, swapped);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums1 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums2 = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.minSwap(nums1, nums2);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
