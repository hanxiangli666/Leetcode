// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/my-calendar-ii/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MyCalendarTwo {
    map<int, int> diff;  // 差分：开始处 +1，结束处 -1
public:
    MyCalendarTwo() {}

    bool book(int startTime, int endTime) {
        diff[startTime]++;
        diff[endTime]--;
        int cur = 0;
        for (auto& [t, d] : diff) {
            if (t >= endTime) break;
            cur += d;
            if (cur >= 3) {  // 出现三重预订，撤销
                diff[startTime]--;
                diff[endTime]++;
                return false;
            }
        }
        return true;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyCalendarTwo> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyCalendarTwo", [&](const vector<string> &) {
				obj = make_unique<MyCalendarTwo>();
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
