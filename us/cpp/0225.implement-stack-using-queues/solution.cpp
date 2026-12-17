// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/implement-stack-using-queues/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MyStack {
    queue<int> q;  // front of q is always the stack top
public:
    MyStack() {}

    void push(int x) {
        q.push(x);
        // rotate the older elements behind x
        for (int i = 0; i + 1 < (int)q.size(); i++) {
            q.push(q.front());
            q.pop();
        }
    }

    int pop() {
        int x = q.front();
        q.pop();
        return x;
    }

    int top() { return q.front(); }

    bool empty() { return q.empty(); }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MyStack> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MyStack", [&](const vector<string> &) {
				obj = make_unique<MyStack>();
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
			{ "top", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->top()));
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
