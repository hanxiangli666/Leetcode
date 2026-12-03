// Created by James at 2026/12/03 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/insert-delete-getrandom-o1/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 数组存值、哈希表存“值 -> 下标”；删除时把末尾元素搬到被删位置，保证 O(1)。
class RandomizedSet {
public:
    RandomizedSet() {}

    bool insert(int val) {
        if (index.count(val)) return false;
        index[val] = nums.size();
        nums.push_back(val);
        return true;
    }

    bool remove(int val) {
        auto it = index.find(val);
        if (it == index.end()) return false;
        int pos = it->second;
        int last = nums.back();
        nums[pos] = last;
        index[last] = pos;
        nums.pop_back();
        index.erase(val);
        return true;
    }

    int getRandom() {
        return nums[rand() % nums.size()];
    }

private:
    vector<int> nums;
    unordered_map<int, int> index;
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<RandomizedSet> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "RandomizedSet", [&](const vector<string> &) {
				obj = make_unique<RandomizedSet>();
				output.push_back("null");
			} },
			{ "insert", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->insert(val)));
			} },
			{ "remove", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->remove(val)));
			} },
			{ "getRandom", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->getRandom()));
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
