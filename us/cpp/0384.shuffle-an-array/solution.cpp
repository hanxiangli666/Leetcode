// Created by James at 2026/12/08 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/shuffle-an-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> original;
public:
    Solution(vector<int>& nums) : original(nums) {}

    vector<int> reset() {
        return original;
    }

    // Fisher-Yates: position i takes a uniform pick from [i, n-1]
    vector<int> shuffle() {
        vector<int> a = original;
        int n = a.size();
        for (int i = 0; i < n; i++) {
            int j = i + rand() % (n - i);
            swap(a[i], a[j]);
        }
        return a;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<Solution> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "Solution", [&](const vector<string> &method_params) {
				vector<int> nums = LeetCodeIO::deserialize<vector<int>>(method_params, 0);
				obj = make_unique<Solution>(nums);
				output.push_back("null");
			} },
			{ "reset", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->reset()));
			} },
			{ "shuffle", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->shuffle()));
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
