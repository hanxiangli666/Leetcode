// Created by James at 2026/12/16 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/maximum-frequency-stack/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class FreqStack {
    unordered_map<int, int> freq;          // 值 -> 出现次数
    unordered_map<int, vector<int>> group; // 次数 -> 按入栈顺序排的值
    int maxFreq = 0;
public:
    FreqStack() {}

    void push(int val) {
        int f = ++freq[val];
        group[f].push_back(val);
        maxFreq = max(maxFreq, f);
    }

    int pop() {
        int val = group[maxFreq].back();
        group[maxFreq].pop_back();
        freq[val]--;
        if (group[maxFreq].empty()) maxFreq--;
        return val;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<FreqStack> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "FreqStack", [&](const vector<string> &) {
				obj = make_unique<FreqStack>();
				output.push_back("null");
			} },
			{ "push", [&](const vector<string> &method_params) {
				int val = LeetCodeIO::deserialize<int>(method_params, 0);
				obj->push(val);
				output.push_back("null");
			} },
			{ "pop", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->pop()));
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
