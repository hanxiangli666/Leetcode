// Created by James at 2026/12/08 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/random-pick-with-weight/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    vector<int> preSum;  // preSum[i] = w[0] + ... + w[i]
public:
    Solution(vector<int>& w) {
        int sum = 0;
        for (int x : w) {
            sum += x;
            preSum.push_back(sum);
        }
    }

    int pickIndex() {
        int total = preSum.back();
        // target in [1, total]; index i owns (preSum[i-1], preSum[i]], exactly w[i] values
        int target = rand() % total + 1;
        return lower_bound(preSum.begin(), preSum.end(), target) - preSum.begin();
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
				vector<int> w = LeetCodeIO::deserialize<vector<int>>(method_params, 0);
				obj = make_unique<Solution>(w);
				output.push_back("null");
			} },
			{ "pickIndex", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->pickIndex()));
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
