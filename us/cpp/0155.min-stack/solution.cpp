// Created by James at 2026/11/29 07:43
// leetgo: 1.5.2
// https://leetcode.com/problems/min-stack/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class MinStack {
    vector<pair<int, int>> st;
public:
    MinStack() {}

    void push(int value) {
        int m = st.empty() ? value : min(value, st.back().second);
        st.push_back({value, m});
    }

    void pop() { st.pop_back(); }

    int top() { return st.back().first; }

    int getMin() { return st.back().second; }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<MinStack> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "MinStack", [&](const vector<string> &) {
				obj = make_unique<MinStack>();
				output.push_back("null");
			} },
			{ "push", [&](const vector<string> &method_params) {
				int value = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->push(value);
				output.push_back("null");
			} },
			{ "pop", [&](const vector<string> &) {
				obj->pop();
				output.push_back("null");
			} },
			{ "top", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->top()));
			} },
			{ "getMin", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->getMin()));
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
