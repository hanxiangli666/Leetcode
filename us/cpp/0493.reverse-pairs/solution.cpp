// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/reverse-pairs/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> temp;

    int mergeSort(vector<int>& nums, int lo, int hi) { // 左闭右开 [lo, hi)
        if (hi - lo < 2) return 0;
        int mid = lo + (hi - lo) / 2;
        int pairs = mergeSort(nums, lo, mid) + mergeSort(nums, mid, hi);
        // 合并之前单独数一遍：两半各自有序，j 只会往右走
        for (int i = lo, j = mid; i < mid; ++i) {
            while (j < hi && nums[i] > 2LL * nums[j]) ++j;
            pairs += j - mid;
        }
        merge(nums.begin() + lo, nums.begin() + mid, nums.begin() + mid, nums.begin() + hi,
              temp.begin() + lo);
        copy(temp.begin() + lo, temp.begin() + hi, nums.begin() + lo);
        return pairs;
    }

public:
    int reversePairs(vector<int>& nums) {
        temp.resize(nums.size());
        return mergeSort(nums, 0, nums.size());
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.reversePairs(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
