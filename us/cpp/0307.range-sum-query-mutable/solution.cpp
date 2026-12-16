// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/range-sum-query-mutable/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class NumArray {
    int n;
    vector<int> tree, a;  // 树状数组，下标从 1 开始
    void add(int i, int d) {
        for (i++; i <= n; i += i & -i) tree[i] += d;
    }
    int prefix(int i) {  // nums[0..i-1] 的和
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
public:
    NumArray(vector<int>& nums) : n(nums.size()), tree(nums.size() + 1, 0), a(nums) {
        for (int i = 0; i < n; i++) add(i, nums[i]);
    }

    void update(int index, int val) {
        add(index, val - a[index]);
        a[index] = val;
    }

    int sumRange(int left, int right) {
        return prefix(right + 1) - prefix(left);
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<NumArray> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "NumArray", [&](const vector<string> &method_params) {
				vector<int> nums = LeetCodeIO::deserialize<vector<int>>(method_params, 0);
				obj = make_unique<NumArray>(nums);
				output.push_back("null");
			} },
			{ "update", [&](const vector<string> &method_params) {
				int index = LeetCodeIO::deserialize<int>(method_params, 0);
				int val = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->update(index, val);
				output.push_back("null");
			} },
			{ "sumRange", [&](const vector<string> &method_params) {
				int left = LeetCodeIO::deserialize<int>(method_params, 0);
				int right = LeetCodeIO::deserialize<int>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->sumRange(left, right)));
			} },
		};
		if (method_names.size() != params.size()) {
			throw LeetCodeIO::Error("method and parameter counts differ");
		}
		for (size_t i = 0; i < method_names.size(); ++i) {
			auto method_params = LeetCodeIO::split_array(params[i]);
			methods.at(method_names[i])(method_params);
		}
		cout << "\noutput: " << LeetCodeIO::join_array(output) << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
