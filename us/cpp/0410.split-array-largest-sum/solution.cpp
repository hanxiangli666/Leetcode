// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/split-array-largest-sum/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 和 1011 同一个模型：猜一个「每段和的上限」，贪心数出至少要切几段，
// 上限越大段数越少，二分找段数不超过 k 的最小上限。
class Solution {
    int partsNeeded(vector<int>& nums, long long limit) {
        int parts = 1;
        long long sum = 0;
        for (int x : nums) {
            if (sum + x > limit) {
                parts++;
                sum = 0;
            }
            sum += x;
        }
        return parts;
    }

public:
    int splitArray(vector<int>& nums, int k) {
        long long left = *max_element(nums.begin(), nums.end());
        long long right = accumulate(nums.begin(), nums.end(), 0LL);
        while (left < right) {
            long long mid = left + (right - left) / 2;
            if (partsNeeded(nums, mid) <= k) right = mid;
            else left = mid + 1;
        }
        return left;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		int k = LeetCodeIO::deserialize<int>(cin);

		Solution obj;
		auto res = obj.splitArray(nums, k);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
