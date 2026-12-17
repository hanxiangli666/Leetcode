// Created by James at 2026/12/17 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/design-browser-history/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class BrowserHistory {
    vector<string> pages;  // pages[0..last] is the valid history
    int cur = 0, last = 0;
public:
    BrowserHistory(string homepage) { pages.push_back(homepage); }

    void visit(string url) {
        // drop everything after cur: the old forward history is gone
        cur++;
        pages.resize(cur);
        pages.push_back(url);
        last = cur;
    }

    string back(int steps) {
        cur = max(0, cur - steps);
        return pages[cur];
    }

    string forward(int steps) {
        cur = min(last, cur + steps);
        return pages[cur];
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<BrowserHistory> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "BrowserHistory", [&](const vector<string> &method_params) {
				string homepage = LeetCodeIO::deserialize<string>(method_params, 0);
				obj = make_unique<BrowserHistory>(homepage);
				output.push_back("null");
			} },
			{ "visit", [&](const vector<string> &method_params) {
				string url = LeetCodeIO::deserialize<string>(method_params, 0);
				obj->visit(url);
				output.push_back("null");
			} },
			{ "back", [&](const vector<string> &method_params) {
				int steps = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->back(steps)));
			} },
			{ "forward", [&](const vector<string> &method_params) {
				int steps = LeetCodeIO::deserialize<int>(method_params, 0);
				output.push_back(LeetCodeIO::serialize(obj->forward(steps)));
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
