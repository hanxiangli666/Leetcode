// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/sort-an-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> temp;

    void mergeSort(vector<int>& nums, int lo, int hi) { // 左闭右开 [lo, hi)
        if (hi - lo < 2) return;
        int mid = lo + (hi - lo) / 2;
        mergeSort(nums, lo, mid);
        mergeSort(nums, mid, hi);
        int i = lo, j = mid;
        for (int k = lo; k < hi; ++k) {
            if (j == hi || (i < mid && nums[i] <= nums[j])) temp[k] = nums[i++];
            else temp[k] = nums[j++];
        }
        copy(temp.begin() + lo, temp.begin() + hi, nums.begin() + lo);
    }

public:
    vector<int> sortArray(vector<int>& nums) {
        temp.resize(nums.size());
        mergeSort(nums, 0, nums.size());
        return nums;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.sortArray(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
