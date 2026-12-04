// Created by James at 2026/12/04 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/non-decreasing-subsequences/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 回溯 + 同层去重：路径保持非递减，长度 >= 2 就收集；同一层用过的数值不再选，避免重复子序列。
class Solution {
    vector<vector<int>> res;
    vector<int> path;
    void backtrack(vector<int>& nums, int start) {
        if (path.size() >= 2) res.push_back(path);
        unordered_set<int> used;  // 本层已经选过的数值
        for (int i = start; i < (int)nums.size(); i++) {
            if (!path.empty() && nums[i] < path.back()) continue;
            if (used.count(nums[i])) continue;
            used.insert(nums[i]);
            path.push_back(nums[i]);
            backtrack(nums, i + 1);
            path.pop_back();
        }
    }

public:
    vector<vector<int>> findSubsequences(vector<int>& nums) {
        backtrack(nums, 0);
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);

		Solution obj;
		auto res = obj.findSubsequences(nums);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
