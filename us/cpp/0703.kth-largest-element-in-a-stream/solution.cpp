// Created by James at 2026/12/08 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/kth-largest-element-in-a-stream/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class KthLargest {
    int k;
    priority_queue<int, vector<int>, greater<int>> pq;  // the k largest, top = k-th largest
public:
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int x : nums) add(x);
    }

    int add(int val) {
        pq.push(val);
        if ((int)pq.size() > k) pq.pop();
        return pq.top();
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<KthLargest> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "KthLargest", [&](const vector<string> &method_params) {
				int k = LeetCodeIO::deserialize<int>(method_params, 0);
				vector<int> nums = LeetCodeIO::deserialize<vector<int>>(method_params, 1);
				obj = make_unique<KthLargest>(k, nums);
				output.push_back("null");
			} },
			{ "add", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->add(val)));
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
