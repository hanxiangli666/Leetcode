// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/snapshot-array/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class SnapshotArray {
    vector<vector<pair<int, int>>> hist;  // 每个位置：{snap_id, 值}
    int snapId = 0;
public:
    SnapshotArray(int length) : hist(length, vector<pair<int, int>>{{0, 0}}) {}

    void set(int index, int val) {
        auto& h = hist[index];
        if (h.back().first == snapId) h.back().second = val;
        else h.emplace_back(snapId, val);
    }

    int snap() {
        return snapId++;  // 返回本次快照编号，之后的修改算下一次
    }

    int get(int index, int snap_id) {
        auto& h = hist[index];
        // 找最后一个 snap_id 不超过目标的记录
        auto it = upper_bound(h.begin(), h.end(), make_pair(snap_id, INT_MAX));
        return prev(it)->second;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<SnapshotArray> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "SnapshotArray", [&](const vector<string> &method_params) {
				int length = LeetCodeIO::deserialize<int>(method_params, 0);
				obj = make_unique<SnapshotArray>(length);
				output.push_back("null");
			} },
			{ "set", [&](const vector<string> &method_params) {
				int index = LeetCodeIO::deserialize<int>(method_params, 0);
				int val = LeetCodeIO::deserialize<int>(method_params, 1);
				obj->set(index, val);
				output.push_back("null");
			} },
			{ "snap", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->snap()));
			} },
			{ "get", [&](const vector<string> &method_params) {
				int index = LeetCodeIO::deserialize<int>(method_params, 0);
				int snap_id = LeetCodeIO::deserialize<int>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->get(index, snap_id)));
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
