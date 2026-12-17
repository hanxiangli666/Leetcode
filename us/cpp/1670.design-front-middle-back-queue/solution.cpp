// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/design-front-middle-back-queue/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class FrontMiddleBackQueue {
    // invariant: left.size() == right.size() or left.size() + 1 == right.size()
    deque<int> left, right;
    void balance() {
        if (left.size() > right.size()) {
            right.push_front(left.back());
            left.pop_back();
        } else if (right.size() > left.size() + 1) {
            left.push_back(right.front());
            right.pop_front();
        }
    }
public:
    FrontMiddleBackQueue() {}

    void pushFront(int val) { left.push_front(val); balance(); }

    void pushMiddle(int val) {
        // the new element becomes the frontmost middle
        if (left.size() < right.size()) left.push_back(val);
        else right.push_front(val);
    }

    void pushBack(int val) { right.push_back(val); balance(); }

    int popFront() {
        if (right.empty()) return -1;
        int x;
        if (left.empty()) { x = right.front(); right.pop_front(); }
        else { x = left.front(); left.pop_front(); }
        balance();
        return x;
    }

    int popMiddle() {
        if (right.empty()) return -1;
        int x;
        if (left.size() == right.size()) { x = left.back(); left.pop_back(); }
        else { x = right.front(); right.pop_front(); }
        return x;
    }

    int popBack() {
        if (right.empty()) return -1;
        int x = right.back();
        right.pop_back();
        balance();
        return x;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<FrontMiddleBackQueue> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "FrontMiddleBackQueue", [&](const vector<string> &) {
				obj = make_unique<FrontMiddleBackQueue>();
				output.push_back("null");
			} },
			{ "pushFront", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->pushFront(val);
				output.push_back("null");
			} },
			{ "pushMiddle", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->pushMiddle(val);
				output.push_back("null");
			} },
			{ "pushBack", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->pushBack(val);
				output.push_back("null");
			} },
			{ "popFront", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->popFront()));
			} },
			{ "popMiddle", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->popMiddle()));
			} },
			{ "popBack", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->popBack()));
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
