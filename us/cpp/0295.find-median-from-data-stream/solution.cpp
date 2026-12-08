// Created by James at 2026/12/08 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/find-median-from-data-stream/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MedianFinder {
    priority_queue<int> small;                             // max-heap: lower half
    priority_queue<int, vector<int>, greater<int>> large;  // min-heap: upper half
public:
    MedianFinder() {}

    // Always pass through the other heap so every element in small <= every element in large;
    // keep small.size() == large.size() or small.size() == large.size() + 1
    void addNum(int num) {
        if (small.size() == large.size()) {
            large.push(num);
            small.push(large.top());
            large.pop();
        } else {
            small.push(num);
            large.push(small.top());
            small.pop();
        }
    }

    double findMedian() {
        if (small.size() > large.size()) return small.top();
        return (small.top() + (double)large.top()) / 2.0;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MedianFinder> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MedianFinder", [&](const vector<string> &) {
				obj = make_unique<MedianFinder>();
				output.push_back("null");
			} },
			{ "addNum", [&](const vector<string> &method_params) {
				int num = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->addNum(num);
				output.push_back("null");
			} },
			{ "findMedian", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->findMedian()));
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
