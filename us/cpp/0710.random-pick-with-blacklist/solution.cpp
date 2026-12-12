// Created by James at 2026/12/12 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/random-pick-with-blacklist/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

// 把可选的数看成挤在前 size 个位置：只在 [0, size) 里随机，
// 落在前段的黑名单数字，提前映射到后段一个不在黑名单里的数。
class Solution {
    int size;                        // 可选数字的个数
    unordered_map<int, int> mapped;  // 前段黑名单数字 -> 后段可用数字
    mt19937 rng{random_device{}()};

public:
    Solution(int n, vector<int>& blacklist) {
        size = n - (int)blacklist.size();
        unordered_set<int> black(blacklist.begin(), blacklist.end());
        int last = n - 1;
        for (int b : blacklist) {
            if (b >= size) continue;  // 本来就在后段，随机不到，不用管
            while (black.count(last)) last--;
            mapped[b] = last--;
        }
    }
    
    int pick() {
        int index = uniform_int_distribution<int>(0, size - 1)(rng);
        auto it = mapped.find(index);
        return it == mapped.end() ? index : it->second;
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
				int n = LeetCodeIO::deserialize<int>(method_params, 0);
				vector<int> blacklist = LeetCodeIO::deserialize<vector<int>>(method_params, 1);
				obj = make_unique<Solution>(n, blacklist);
				output.push_back("null");
			} },
			{ "pick", [&](const vector<string> &) {
				output.push_back(LeetCodeIO::serialize(obj->pick()));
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
