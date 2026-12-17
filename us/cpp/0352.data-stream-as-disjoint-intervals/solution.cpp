// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/data-stream-as-disjoint-intervals/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class SummaryRanges {
    map<int, int> iv;  // start -> end, disjoint and non-adjacent
public:
    SummaryRanges() {}

    void addNum(int value) {
        auto r = iv.upper_bound(value);          // first interval starting after value
        int s = value, e = value;
        if (r != iv.begin()) {
            auto l = prev(r);
            if (l->second >= value) return;      // already covered
            if (l->second + 1 == value) {        // joins the left interval
                s = l->first;
                iv.erase(l);
            }
        }
        if (r != iv.end() && r->first == value + 1) {  // joins the right interval (maybe both)
            e = r->second;
            iv.erase(r);
        }
        iv[s] = e;
    }

    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        for (auto& [s, e] : iv) res.push_back({s, e});
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<SummaryRanges> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "SummaryRanges", [&](const vector<string> &) {
				obj = make_unique<SummaryRanges>();
				output.push_back("null");
			} },
			{ "addNum", [&](const vector<string> &method_params) {
				int value = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->addNum(value);
				output.push_back("null");
			} },
			{ "getIntervals", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->getIntervals()));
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
