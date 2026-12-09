// Created by James at 2026/12/09 08:48
// leetgo: 1.5.2
// https://leetcode.com/problems/longest-common-prefix/

#include <bits/stdc++.h>
#include "LC_IO.h"
using namespace std;

// @lc code=begin

class Solution {
public:
    // Scan column by column; stop at the first column where any string ends or differs
    string longestCommonPrefix(vector<string>& strs) {
        const string& first = strs[0];
        for (int col = 0; col < (int)first.size(); col++) {
            for (int row = 1; row < (int)strs.size(); row++) {
                if (col >= (int)strs[row].size() || strs[row][col] != first[col]) {
                    return first.substr(0, col);
                }
            }
        }
        return first;
    }
};

// @lc code=end

int main() {
	ios_base::sync_with_stdio(false);
	try {
		vector<string> strs = LeetCodeIO::deserialize<vector<string>>(cin);

		Solution obj;
		auto res = obj.longestCommonPrefix(strs);

		stringstream out_stream;
		LeetCodeIO::print(out_stream, res);
		cout << "\noutput: " << out_stream.rdbuf() << '\n';
	} catch (const LeetCodeIO::Error &error) {
		cerr << "LC_IO: " << error.what() << '\n';
		return 2;
	}
	return 0;
}
