// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/implement-queue-using-stacks/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MyQueue {
    stack<int> in, out;  // in: newly pushed; out: reversed, top = queue front
    void move() {
        if (out.empty())
            while (!in.empty()) { out.push(in.top()); in.pop(); }
    }
public:
    MyQueue() {}

    void push(int x) { in.push(x); }

    int pop() {
        move();
        int x = out.top();
        out.pop();
        return x;
    }

    int peek() {
        move();
        return out.top();
    }

    bool empty() { return in.empty() && out.empty(); }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyQueue> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyQueue", [&](const vector<string> &) {
				obj = make_unique<MyQueue>();
				output.push_back("null");
			} },
			{ "push", [&](const vector<string> &method_params) {
				int x = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->push(x);
				output.push_back("null");
			} },
			{ "pop", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->pop()));
			} },
			{ "peek", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->peek()));
			} },
			{ "empty", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->empty()));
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
