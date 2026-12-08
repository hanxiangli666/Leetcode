// Created by James at 2026/12/08 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/linked-list-random-node/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    ListNode* head;
public:
    Solution(ListNode* head) : head(head) {}

    // Reservoir sampling: the i-th node replaces the answer with probability 1/i
    int getRandom() {
        int i = 0, res = 0;
        for (ListNode* p = head; p != nullptr; p = p->next) {
            i++;
            if (rand() % i == 0) res = p->val;
        }
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		auto method_names = LeetCodeIO::deserialize<vector<string>>(cin);
		auto params = LeetCodeIO::split_array(cin);

		unique_ptr<Solution> obj;
		vector<string> output;
		const unordered_map<string, function<void(const vector<string> &)>> methods = {
			{ "Solution", [&](const vector<string> &method_params) {
				ListNode* head = LeetCodeIO::deserialize<ListNode*>(method_params, 0);
				obj = make_unique<Solution>(head);
				output.push_back("null");
			} },
			{ "getRandom", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->getRandom()));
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
