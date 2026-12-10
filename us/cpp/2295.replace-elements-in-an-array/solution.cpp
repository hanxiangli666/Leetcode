// Created by James at 2026/12/10 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/replace-elements-in-an-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;  // value -> index
        for (int i = 0; i < (int)nums.size(); i++) pos[nums[i]] = i;
        for (auto& op : operations) {
            int i = pos[op[0]];
            pos.erase(op[0]);
            nums[i] = op[1];
            pos[op[1]] = i;
        }
        return nums;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<int> nums = LeetCodeIO::deserialize<vector<int>>(cin);
		vector<vector<int>> operations = LeetCodeIO::deserialize<vector<vector<int>>>(cin);

		Solution obj;
		auto res = obj.arrayChange(nums, operations);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
