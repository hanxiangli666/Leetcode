// Created by James at 2026/12/24 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/number-of-longest-increasing-subsequence/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // len[i]：以 nums[i] 结尾的最长递增子序列有多长
    // cnt[i]：这样的子序列有几个（中间值可能超出 int，用无符号数避免溢出报错）
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size(), longest = 0;
        unsigned total = 0;
        vector<int> len(n, 1);
        vector<unsigned> cnt(n, 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[j] >= nums[i]) continue;
                if (len[j] + 1 > len[i]) {
                    // 找到更长的，个数重新算
                    len[i] = len[j] + 1;
                    cnt[i] = cnt[j];
                } else if (len[j] + 1 == len[i]) {
                    // 一样长，个数累加
                    cnt[i] += cnt[j];
                }
            }
            if (len[i] > longest) {
                longest = len[i];
                total = cnt[i];
            } else if (len[i] == longest) {
                total += cnt[i];
            }
        }
        return (int)total;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.findNumberOfLIS(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
