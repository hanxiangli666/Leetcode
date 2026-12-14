// Created by James at 2026/12/14 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/count-of-smaller-numbers-after-self/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> order, temp, counts; // order 里放下标，这样排序后还知道原来是谁

    void mergeSort(const vector<int>& nums, int lo, int hi) { // 左闭右开 [lo, hi)
        if (hi - lo < 2) return;
        int mid = lo + (hi - lo) / 2;
        mergeSort(nums, lo, mid);
        mergeSort(nums, mid, hi);
        int i = lo, j = mid;
        for (int k = lo; k < hi; ++k) {
            if (j == hi || (i < mid && nums[order[i]] <= nums[order[j]])) {
                counts[order[i]] += j - mid; // 右半边已经先放走的，都比它小
                temp[k] = order[i++];
            } else {
                temp[k] = order[j++];
            }
        }
        copy(temp.begin() + lo, temp.begin() + hi, order.begin() + lo);
    }

public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        order.resize(n);
        temp.resize(n);
        counts.assign(n, 0);
        iota(order.begin(), order.end(), 0);
        mergeSort(nums, 0, n);
        return counts;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.countSmaller(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
