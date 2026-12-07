// Created by James at 2026/12/07 08:49
// leetgo: 1.5.2
// https://leetcode.com/problems/different-ways-to-add-parentheses/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    unordered_map<string, vector<int>> memo;

    vector<int> diffWaysToCompute(string expression) {
        if (memo.count(expression)) return memo[expression];
        vector<int> res;
        // split at every operator: left part and right part are independent subproblems
        for (int i = 0; i < (int)expression.size(); i++) {
            char c = expression[i];
            if (c != '+' && c != '-' && c != '*') continue;
            vector<int> left = diffWaysToCompute(expression.substr(0, i));
            vector<int> right = diffWaysToCompute(expression.substr(i + 1));
            for (int a : left)
                for (int b : right)
                    res.push_back(c == '+' ? a + b : c == '-' ? a - b : a * b);
        }
        // no operator: the expression is a single number
        if (res.empty()) res.push_back(stoi(expression));
        memo[expression] = res;
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string expression = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.diffWaysToCompute(expression);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
