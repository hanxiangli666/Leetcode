// Created by James at 2026/12/03 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/my-calendar-i/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 有序 map 存 起点 -> 终点；新区间只需和“后一个”与“前一个”已订区间比较是否重叠。
class MyCalendar {
public:
    MyCalendar() {}

    bool book(int startTime, int endTime) {
        auto next = booked.lower_bound(startTime);
        if (next != booked.end() && next->first < endTime) return false;
        if (next != booked.begin()) {
            auto prev = std::prev(next);
            if (prev->second > startTime) return false;
        }
        booked[startTime] = endTime;
        return true;
    }

private:
    map<int, int> booked;
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyCalendar> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyCalendar", [&](const vector<string> &) {
				obj = make_unique<MyCalendar>();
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
