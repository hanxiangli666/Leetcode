// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/time-based-key-value-store/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class TimeMap {
    unordered_map<string, vector<pair<int, string>>> data;  // 时间戳严格递增，天然有序
public:
    TimeMap() {}

    void set(string key, string value, int timestamp) {
        data[key].emplace_back(timestamp, value);
    }

    string get(string key, int timestamp) {
        auto it = data.find(key);
        if (it == data.end()) return "";
        auto& v = it->second;
        // 找第一个时间戳 > timestamp 的位置，前一个就是答案
        int lo = 0, hi = v.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (v[mid].first <= timestamp) lo = mid + 1;
            else hi = mid;
        }
        return lo == 0 ? "" : v[lo - 1].second;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<TimeMap> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "TimeMap", [&](const vector<string> &) {
				obj = make_unique<TimeMap>();
				output.push_back("null");
			} },
			{ "set", [&](const vector<string> &method_params) {
				string key = LeetCodeIO::deserialize<string>(method_params, 0);
				string value = LeetCodeIO::deserialize<string>(method_params, 1);
				int timestamp = LeetCodeIO::deserialize<int>(method_params, 2);
				obj->set(key, value, timestamp);
				output.push_back("null");
			} },
			{ "get", [&](const vector<string> &method_params) {
				string key = LeetCodeIO::deserialize<string>(method_params, 0);
				int timestamp = LeetCodeIO::deserialize<int>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->get(key, timestamp)));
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
