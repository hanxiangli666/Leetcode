// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/4sum-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 四个数组对半分：先统计前两组所有和的出现次数，
// 再枚举后两组的和，查它的相反数出现过几次。
class Solution {
public:
    int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        unordered_map<int, int> count;
        for (int a : nums1)
            for (int b : nums2) count[a + b]++;

        int res = 0;
        for (int c : nums3)
            for (int d : nums4) {
                auto it = count.find(-(c + d));
                if (it != count.end()) res += it->second;
            }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums1 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums2 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums3 = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<int> nums4 = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.fourSumCount(nums1, nums2, nums3, nums4);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
