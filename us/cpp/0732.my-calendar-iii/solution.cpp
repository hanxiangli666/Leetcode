// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/my-calendar-iii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MyCalendarThree {
    map<int, int> diff;  // difference array on time points
public:
    MyCalendarThree() {}

    int book(int startTime, int endTime) {
        diff[startTime]++;
        diff[endTime]--;
        int cur = 0, best = 0;
        for (auto& [t, d] : diff) {   // sweep: running sum = overlap count
            cur += d;
            best = max(best, cur);
        }
        return best;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyCalendarThree> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyCalendarThree", [&](const vector<string> &) {
				obj = make_unique<MyCalendarThree>();
				output.push_back("null");
			} },
			{ "book", [&](const vector<string> &method_params) {
				int startTime = LeetCodeIO::deserialize<int>(method_params, 0);
				int endTime = LeetCodeIO::deserialize<int>(method_params, 1);
				output.push_back(LeetCodeIO::serialize(obj->book(startTime, endTime)));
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
