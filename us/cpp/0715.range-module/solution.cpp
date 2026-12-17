// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/range-module/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class RangeModule {
    map<int, int> iv;  // start -> end, half-open [start, end), disjoint
public:
    RangeModule() {}

    void addRange(int left, int right) {
        auto it = iv.upper_bound(left);
        if (it != iv.begin() && prev(it)->second >= left) it = prev(it);
        // absorb every interval that touches [left, right)
        while (it != iv.end() && it->first <= right) {
            left = min(left, it->first);
            right = max(right, it->second);
            it = iv.erase(it);
        }
        iv[left] = right;
    }

    bool queryRange(int left, int right) {
        auto it = iv.upper_bound(left);
        if (it == iv.begin()) return false;
        --it;
        return it->second >= right;
    }

    void removeRange(int left, int right) {
        auto it = iv.upper_bound(left);
        if (it != iv.begin() && prev(it)->second > left) it = prev(it);
        vector<pair<int, int>> keep;  // leftover pieces outside [left, right)
        while (it != iv.end() && it->first < right) {
            if (it->first < left) keep.push_back({it->first, left});
            if (it->second > right) keep.push_back({right, it->second});
            it = iv.erase(it);
        }
        for (auto& [s, e] : keep) iv[s] = e;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<RangeModule> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "RangeModule", [&](const vector<string> &) {
				obj = make_unique<RangeModule>();
				output.push_back("null");
			} },
			{ "addRange", [&](const vector<string> &method_params) {
				int left = LeetCodeIO::deserialize<int>(method_params, 0);
				int right = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->addRange(left, right);
				output.push_back("null");
			} },
			{ "queryRange", [&](const vector<string> &method_params) {
				int left = LeetCodeIO::deserialize<int>(method_params, 0);
				int right = LeetCodeIO::deserialize<int>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->queryRange(left, right)));
			} },
			{ "removeRange", [&](const vector<string> &method_params) {
				int left = LeetCodeIO::deserialize<int>(method_params, 0);
				int right = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->removeRange(left, right);
				output.push_back("null");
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
