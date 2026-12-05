// Created by James at 2026/12/05 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/letter-combinations-of-a-phone-number/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
    const vector<string> keys = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    vector<string> res;
    string path;

    void backtrack(const string& digits, int i) {
        if (i == (int)digits.size()) {
            res.push_back(path);
            return;
        }
        for (char c : keys[digits[i] - '0']) {
            path.push_back(c);
            backtrack(digits, i + 1);
            path.pop_back();
        }
    }

public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
        backtrack(digits, 0);
        return res;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		string digits = LeetCodeIO::deserialize<string>(cin);

		Solution obj;
		auto res = obj.letterCombinations(digits);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
